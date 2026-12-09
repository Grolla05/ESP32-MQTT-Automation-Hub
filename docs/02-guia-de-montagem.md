# 02 — Guia de montagem

← Anterior: [01 — Visão geral](01-visao-geral.md) · [Índice](README.md) · Próximo: [03 — Hardware e esquemático](03-hardware-e-esquematico.md) →

> Montar o circuito na protoboard olhando o esquemático [`Esquemático/mqtt_automation_hub.asc`](../Esquemático/mqtt_automation_hub.asc).

---

## 1. Peças

**Tabela 1 — Lista de materiais**

| Componente | Qtd | Função |
|---|:---:|---|
| ESP32 DevKit (WROOM-32) | 1 | Cérebro, Wi-Fi e cliente MQTT |
| LDR + resistor 10 kΩ | 1 + 1 | Luminosidade (divisor no GPIO34) |
| Potenciômetro 10 kΩ linear | 1 | Valor analógico ajustável (GPIO35) |
| Botão táctil | 2 | Eventos `btn1` / `btn2` |
| LED 5 mm + resistor 220 Ω | 1 + 1 | Atuador com brilho PWM |
| Buzzer **passivo** + resistor 100 Ω | 1 + 1 | Atuador sonoro (tom de 2 kHz) |
| Transistor 2N2222 + resistor 1 kΩ | 1 + 1 | Driver da bobina do relé |
| Relé 5 V (bobina ~70 Ω) + diodo 1N4148 (ou 1N4007) | 1 + 1 | Carga chaveada + proteção contra o pico da bobina |
| Protoboard, jumpers, cabo USB | — | Montagem e alimentação |

## 2. Passo a passo

1. **Trilhos:** ligue o `3V3` do ESP32 num trilho e o `GND` no outro. O `VIN` (5 V do USB) vai só para a bobina do relé.
2. **LDR:** uma perna no `3V3`, a outra no **GPIO34**; resistor de 10 kΩ do GPIO34 ao GND.
3. **Potenciômetro:** pontas em `3V3` e GND, pino do meio no **GPIO35**. Nunca ligue as pontas em 5 V.
4. **Botões:** botão 1 entre **GPIO25** e GND; botão 2 entre **GPIO26** e GND (pull-up interno no firmware).
5. **LED:** GPIO18 → resistor 220 Ω → perna longa do LED; perna curta no GND.
6. **Buzzer:** GPIO19 → resistor 100 Ω → `+` do buzzer; `−` no GND.
7. **Relé:** GPIO23 → resistor 1 kΩ → base do 2N2222; emissor no GND; coletor numa ponta da bobina; outra ponta da bobina no `VIN`. Diodo **sobre a bobina**, com a faixa (catodo) no lado do `VIN`.
8. Alimente pelo USB, abra o Serial Monitor (115200) e confira as mensagens `[wifi]` e `[mqtt]`.

## 3. Ligações

**Tabela 2 — ESP32 ↔ componente**

| ESP32 | Componente | Observação |
|---|---|---|
| GPIO34 | Divisor LDR | ADC1: continua funcionando com Wi-Fi |
| GPIO35 | Cursor do potenciômetro | ADC1 |
| GPIO25 / GPIO26 | Botão 1 / Botão 2 → GND | `INPUT_PULLUP` |
| GPIO18 | 220 Ω → LED → GND | LEDC 5 kHz, 8 bits |
| GPIO19 | 100 Ω → buzzer → GND | LEDC 2 kHz |
| GPIO23 | 1 kΩ → base do 2N2222 | Bobina entre `VIN` e coletor |
| 3V3 / VIN / GND | Sensores / bobina / comum | GND sempre comum |

## 4. Checklist antes de ligar

- [ ] Nenhum fio de 5 V encostando em GPIO (o ESP32 é 3,3 V)
- [ ] Diodo do relé com o catodo no `VIN` (invertido = curto quando o transistor conduz)
- [ ] LED com a perna longa do lado do resistor
- [ ] Buzzer é **passivo** (o ativo também apita, mas ignora o tom do PWM)
- [ ] `secrets.h` preenchido com Wi-Fi 2,4 GHz e IP do broker
