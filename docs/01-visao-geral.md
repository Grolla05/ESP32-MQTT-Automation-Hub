# 01 — Visão geral

[Índice](README.md) · Próximo: [02 — Guia de montagem](02-guia-de-montagem.md) →

> O que o projeto faz e como as peças conversam.

---

## 1. Objetivo

Mostrar MQTT **do jeito certo** num ESP32: tópicos bem desenhados, `retained` onde faz sentido, **LWT** para saber se o dispositivo caiu, **reconexão com resubscribe**, publicação **só em mudança** e proteção contra **loop de eco**. Tudo com um broker próprio (Mosquitto) protegido por usuário e senha, porque num broker público qualquer pessoa lê e manda comandos.

## 2. Como funciona

```mermaid
flowchart LR
    subgraph ESP32
      S["LDR · POT · BTN1 · BTN2"] -->|"publica sensor/*"| P((PubSubClient))
      P -->|"cmd/+"| A["LED · Buzzer · Relé"]
      A -->|"publica &lt;atuador&gt;/state"| P
    end
    P <-->|"MQTT 1883<br/>usuário/senha"| B[("Mosquitto")]
    B <--> N["Node-RED<br/>dashboard + automação"]
    B <--> C["MQTT Explorer /<br/>celular / mosquitto_pub"]
```

**Figura 1 — Fluxo publish/subscribe**

1. Os sensores são lidos no `loop()`; cada leitura passa pela banda morta e só vira mensagem quando muda.
2. Um comando publicado em `casa/esp32/cmd/<atuador>` chega ao ESP32, é validado e aplicado aos pinos.
3. O ESP32 confirma o novo estado em `casa/esp32/<atuador>/state` (retained): o dashboard sempre mostra a verdade.
4. Se o ESP32 sumir sem se despedir, o broker publica `offline` em `casa/esp32/status` (LWT).

## 3. Tópicos

Payload sempre **texto cru** (não JSON): é simples de mandar pelo MQTT Explorer, pelo celular ou por um `mosquitto_pub`, e não exige parser no ESP32.

**Tabela 1 — Árvore de tópicos**

| Tópico | Direção | Payload | Retained |
|---|---|---|:---:|
| `casa/esp32/status` | ESP32 → broker | `online` / `offline` (LWT) | ✅ |
| `casa/esp32/sensor/ldr` | ESP32 → broker | `0`–`100` (% de luz) | ✅ |
| `casa/esp32/sensor/pot` | ESP32 → broker | `0`–`100` (%) | ✅ |
| `casa/esp32/sensor/btn1` · `btn2` | ESP32 → broker | `1` apertado / `0` solto | ❌ (evento) |
| `casa/esp32/cmd/led` | broker → ESP32 | `0`–`100`, `ON` (último brilho), `OFF`, `TOGGLE` | — |
| `casa/esp32/cmd/buzzer` | broker → ESP32 | `ON`/`1`, `OFF`/`0`, `TOGGLE`, `BEEP` (200 ms) | — |
| `casa/esp32/cmd/rele` | broker → ESP32 | `ON`/`1`, `OFF`/`0`, `TOGGLE` | — |
| `casa/esp32/<atuador>/state` | ESP32 → broker | LED `0`–`100`, buzzer/relé `ON`/`OFF` | ✅ |

O ESP32 assina **`casa/esp32/cmd/+`** com QoS 1. Como o estado mora em `casa/esp32/<atuador>/state` (fora de `cmd/`), ele nunca recebe a própria confirmação de volta.

## 4. Dashboard

O fluxo [`dashboard/flows.json`](../dashboard/flows.json) traz medidores do LDR e do potenciômetro, estado dos botões, slider do LED, chaves do relé e do buzzer, botão de bip, status online/offline e uma automação de exemplo: **botão 1 do ESP32 alterna o relé**, passando pelo broker. A regra mora no Node-RED, não no firmware.
