# 09 — Contribuindo

← Anterior: [07 — Solução de problemas](07-solucao-de-problemas.md) · [Índice](README.md)

> Como alterar o projeto sem quebrar nada.

---

## 1. Fluxo de trabalho

```mermaid
flowchart LR
    A["1. Escrever o teste<br/>da mudança"] --> B["2. Implementar no<br/>.h/.cpp ou .ino"]
    B --> C["3. make -C tests"]
    C --> D["4. Atualizar esquemático<br/>e docs se mudou"]
    D --> E["5. Commit em branch"]
    E --> F["6. Pull request<br/>CI verde"]
```

**Figura 1 — Fluxo adotado no repositório**

- **Branches:** trabalhe numa branch (`feat/...`, `fix/...`) e abra pull request para `main`.
- **CI:** o PR só entra com os dois jobs verdes (testes e compilação para ESP32).
- **Template:** o PR já abre com o [modelo](../.github/PULL_REQUEST_TEMPLATE.md) (resumo, tipo, como testar, checklist).

## 2. Convenções

| Regra | Detalhe |
| --- | --- |
| Lógica × hardware | Decisões em `.h/.cpp` puros (sem `Arduino.h`); `.ino` só lê pinos e fala com a rede |
| Tempo | Entra como parâmetro (`uint32_t agora`), nunca `millis()` dentro da lógica |
| Tópicos | Sempre via `topicos.h`; estado nunca dentro de `cmd/` |
| Bibliotecas | Toda lib nova vai no `sketch.yaml` com nome exato e versão fixa |
| Segredos | Nunca versione `secrets.h` nem `broker/config/passwd` |
| Esquemático | Texto em ASCII; conferir com `python tools/asc_render.py "Esquemático/mqtt_automation_hub.asc" -o docs/prints/esquematico.png` (zero erros/avisos) |

## 3. Checklist do PR

- [ ] `make -C tests` passa
- [ ] Sketch compila (CI)
- [ ] Testado na placa real (descrever)
- [ ] Esquemático `.asc` e `docs/prints/esquematico.png` atualizados se mudou hardware
- [ ] Documentação atualizada
- [ ] `secrets.h` não versionado
