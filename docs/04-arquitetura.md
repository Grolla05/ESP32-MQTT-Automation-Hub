# 04 — Arquitetura do firmware

← Anterior: [03 — Hardware e esquemático](03-hardware-e-esquematico.md) · [Índice](README.md) · Próximo: [05 — Build e ambiente](05-build-e-ambiente.md) →

> Como o código está dividido e por quê.

---

## 1. Módulos

```
sketch_mqtt_automation_hub/
├── sketch_mqtt_automation_hub.ino   # só "cola": pinos, Wi-Fi, PubSubClient, loop
├── topicos.h/.cpp                   # montagem/validação de tópicos
├── roteador.h/.cpp                  # tópico + payload -> Comando validado
├── atuadores.h/.cpp                 # estado do LED/buzzer/relé, BEEP com timer, gama PWM
├── anti_eco.h/.cpp                  # publica estado só quando o texto muda
├── banda_morta.h/.cpp               # banda morta + intervalo mínimo + heartbeat
├── leitura.h/.cpp                   # mV -> %, filtro EMA do ADC
├── debounce.h/.cpp                  # debounce dos botões
├── secrets_example.h                # modelo das credenciais
└── sketch.yaml                      # core esp32 3.1.1 + PubSubClient 2.8 (CI)
```

Toda a lógica fica em C++ puro, **sem `Arduino.h`**, com o tempo entrando como parâmetro (`uint32_t agora`). O `.ino` só lê pinos, chama a lógica e fala com a rede. Assim a lógica roda e é testada no PC.

## 2. Fluxo de um comando

```mermaid
sequenceDiagram
    participant D as Dashboard
    participant B as Mosquitto
    participant E as ESP32
    D->>B: casa/esp32/cmd/led = 40
    B->>E: entrega (QoS 1)
    E->>E: roteia() valida · Atuadores::aplica() muda o LED
    E->>B: casa/esp32/led/state = 40 (retained)
    B->>D: estado confirmado (slider não reenvia: passthru=false)
```

**Figura 1 — Comando e confirmação**

O callback do PubSubClient **só valida e aplica**. O publish do estado acontece depois, no `loop()`, porque o buffer de tópico/payload do PubSubClient é reaproveitado e seria sobrescrito.

## 3. Anti-eco

**Tabela 1 — As três camadas**

| Camada | Onde | O que impede |
|---|---|---|
| Estado fora de `cmd/` | `topicos` | A assinatura `cmd/+` nunca recebe `.../state` |
| Roteador estrito | `roteador` | Qualquer tópico que não seja exatamente `casa/esp32/cmd/<atuador>` é recusado (`TOPICO_FORA`) |
| Publish só em mudança | `atuadores` + `anti_eco` | Comando que não muda nada não gera publish; `EstadoPublicado` compara com o último texto enviado |

No Node-RED, os widgets usam `passthru = false`: receber o estado não reenvia comando.

## 4. Banda morta dos sensores

`PublicadorBandaMorta` libera publish quando a leitura anda **≥ 2 %** desde o último valor **enviado** (deriva lenta também acaba publicando), respeitando um **intervalo mínimo de 250 ms** e um **heartbeat de 60 s**. Antes disso, um filtro EMA (≈ média de 8 leituras a cada 50 ms) tira o ruído do ADC.

## 5. Conexão

- **Wi-Fi:** tenta de novo a cada 10 s, sem travar o loop.
- **MQTT:** a cada 5 s, `connect()` com LWT (`casa/esp32/status`, QoS 1, retained, `offline`). Ao conectar: publica `online`, assina `cmd/+`, invalida os estados publicados e reinicia a banda morta, para republicar tudo.
- `mqtt.loop()` é chamado em toda volta do `loop()` (keepalive de 15 s); `setSocketTimeout(3)` limita o tempo travado se o broker estiver fora.
- Sessão limpa: comando enviado com o ESP32 offline se perde; o estado confiável está nos tópicos `state` retained.
