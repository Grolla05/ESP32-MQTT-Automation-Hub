# 06 — Testes

← Anterior: [05 — Build e ambiente](05-build-e-ambiente.md) · [Índice](README.md) · Próximo: [07 — Solução de problemas](07-solucao-de-problemas.md) →

> 58 testes automatizados da lógica, rodando no PC, sem placa.

---

## 1. Rodar

```bash
make -C tests            # Linux / macOS / CI
mingw32-make -C tests    # Windows (MSYS2 UCRT64)
```

O `Makefile` compila cada `tests/test_*.cpp` junto com todos os `.cpp` do sketch (`g++ -std=c++17 -Wall -Wextra -Werror`) e o **Unity** vendorizado em `tests/vendor/unity/`.

## 2. O que é testado

**Tabela 1 — Suítes**

| Suíte | Testes | O que cobre |
|---|:---:|---|
| `test_roteador` | 12 | parse tópico → atuador, payloads válidos/inválidos, faixa, tamanho, bytes binários, payload sem `\0`, eco de `.../state` recusado |
| `test_atuadores` | 11 | ON/OFF/TOGGLE, último brilho, BEEP com timer e overflow do `millis()`, máscara de mudança, curva gama |
| `test_banda_morta` | 11 | banda, deriva lenta, intervalo mínimo, heartbeat, reinício, overflow do `millis()` |
| `test_leitura` | 8 | conversão mV → %, saturação, faixa invertida, filtro EMA |
| `test_topicos` | 6 | montagem dos tópicos, curingas e segmentos inválidos, buffer pequeno |
| `test_anti_eco` | 5 | publish só em mudança, falha mantém pendente, invalidação após reconectar |
| `test_debounce` | 5 | ruído curto, borda única por pressão |

Rede, rádio e pinos ficam fora (teste manual na placa).

## 3. CI

O workflow [`.github/workflows/ci.yml`](../.github/workflows/ci.yml) roda em todo push e pull request:

1. **Testes unitários (host):** `make -C tests`.
2. **Compilar firmware (ESP32):** `arduino-cli compile --profile ci` com core e bibliotecas do `sketch.yaml`.

## 4. Adicionar um teste

1. Crie `tests/test_<modulo>.cpp` com `setUp()`, `tearDown()` e `main()` chamando `RUN_TEST`.
2. A lógica testada precisa estar num `.h/.cpp` do sketch **sem `Arduino.h`**.
3. Rode `mingw32-make -C tests` (o Makefile descobre o arquivo sozinho).
