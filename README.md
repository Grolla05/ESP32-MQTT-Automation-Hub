<div align="center">

# 📡 Central MQTT de Automação

**ESP32 como nó de automação residencial: sensores publicam, atuadores obedecem, tudo por MQTT com broker próprio, LWT e dashboard no Node-RED**

[![Arduino](https://img.shields.io/badge/Arduino-ESP32-00979D?style=for-the-badge&logo=Arduino&logoColor=white)](https://www.arduino.cc/)
[![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![MQTT](https://img.shields.io/badge/MQTT-660066?style=for-the-badge&logo=mqtt&logoColor=white)](https://mqtt.org/)
[![CI](https://github.com/Grolla05/ESP32-MQTT-Automation-Hub/actions/workflows/ci.yml/badge.svg)](https://github.com/Grolla05/ESP32-MQTT-Automation-Hub/actions/workflows/ci.yml)
[![MIT License](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)](LICENSE)

[**🧭 Tópicos**](#-tópicos-mqtt) · [**🐳 Broker**](#-broker-e-dashboard) · [**🧪 Testes**](#-testes)

</div>

---

> **Status:** 🟡 software pronto. Firmware, broker (Docker), dashboard Node-RED, esquemático e **58 testes automatizados** da lógica estão prontos, e o CI compila o firmware para ESP32 a cada push. **Falta só** montar o circuito com base no esquemático LTspice e testar na placa real.

## 📋 Descrição

A **Central MQTT de Automação** transforma um ESP32 em um nó de automação no padrão de mercado para IoT: **publish/subscribe**. Um LDR, um potenciômetro e dois botões **publicam** leituras no broker; um LED (PWM), um buzzer e um relé acionado por transistor **assinam** tópicos de comando e confirmam o próprio estado de volta.

O broker é um **Mosquitto local** (Docker) com **usuário/senha e ACL**, porque broker público é lido e comandado por qualquer um. O dashboard é um fluxo **Node-RED** pronto para importar, com medidores, slider do LED, chaves e uma automação de exemplo (botão 1 do ESP32 alterna o relé passando pelo broker).

O foco do projeto é fazer MQTT **do jeito certo**: tópicos bem desenhados, `retained` onde faz sentido, **LWT** para saber se o ESP32 caiu, **reconexão com resubscribe**, publicação **só em mudança** (banda morta) e proteção contra **loop de eco**.

---

## ✨ Destaques

- 🧭 **Árvore de tópicos** `casa/esp32/...` com sensores, comandos, estados e status separados
- 💀 **LWT**: `casa/esp32/status` vira `offline` (retained) sozinho se o ESP32 sumir; `online` ao conectar
- 🔁 **Reconexão não bloqueante** de Wi-Fi e MQTT, com resubscribe e republicação do estado
- 📉 **Banda morta** de 2 % + intervalo mínimo + heartbeat de 60 s: o broker não é inundado com ruído do ADC
- 🔇 **Anti-eco** em três camadas: estado fora de `cmd/`, roteador que recusa tudo fora de `cmd/<atuador>` e publish do estado só quando ele muda
- ✅ **Validação de payload**: texto cru, sem diferenciar maiúsculas, com faixa, tamanho máximo e bytes inválidos recusados
- 🐳 **Mosquitto + Node-RED** em um `docker compose up`
- 🧪 **58 testes Unity** rodando no PC, sem placa, e CI no GitHub Actions

---

## ⚙️ Componentes Utilizados

| Componente | Qtd | Função |
|---|:---:|---|
| ESP32 DevKit (WROOM-32) | 1 | Cérebro, Wi-Fi e cliente MQTT |
| LDR + resistor 10 kΩ | 1 + 1 | Luminosidade (divisor no GPIO34) |
| Potenciômetro 10 kΩ | 1 | Valor analógico ajustável (GPIO35) |
| Botão táctil | 2 | Eventos `btn1` / `btn2` |
| LED + resistor 220 Ω | 1 + 1 | Atuador com brilho PWM |
| Buzzer passivo + resistor 100 Ω | 1 + 1 | Atuador sonoro (tom de 2 kHz) |
| Transistor 2N2222 + resistor 1 kΩ | 1 + 1 | Driver da bobina do relé |
| Relé 5 V + diodo 1N4148 | 1 + 1 | Carga chaveada + proteção contra pico da bobina |
| Protoboard, jumpers, cabo USB | — | Montagem e alimentação |

---

## 🔌 Ligações

| ESP32 | Componente | Observação |
|---|---|---|
| GPIO34 | Divisor LDR (LDR no 3V3, 10 kΩ no GND) | ADC1: continua funcionando com Wi-Fi |
| GPIO35 | Cursor do potenciômetro (pontas em 3V3/GND) | ADC1 |
| GPIO25 / GPIO26 | Botão 1 / Botão 2 (outro lado no GND) | `INPUT_PULLUP` |
| GPIO18 | 220 Ω → LED → GND | LEDC 5 kHz, 8 bits, curva gama |
| GPIO19 | 100 Ω → buzzer passivo → GND | LEDC 2 kHz |
| GPIO23 | 1 kΩ → base do 2N2222 | Bobina entre 5 V e coletor, diodo em antiparalelo |
| VIN / 3V3 / GND | 5 V da bobina / sensores / comum | GND sempre comum |

> 💡 O **ADC2 para de funcionar com Wi-Fi ligado**, por isso LDR e potenciômetro ficam no ADC1 (GPIO32–39). Strapping pins (0, 2, 12, 15) não são usados.

### Esquemático

O circuito completo está em [`Esquemático/mqtt_automation_hub.asc`](Esquemático/mqtt_automation_hub.asc), compatível com o **LTspice**, dividido em blocos (alimentação + sensores, ESP32, atuadores) com nomes de rede claros e o passo a passo de montagem. Os símbolos próprios (`ESP32_MQTT.asy`, `BTN.asy`) e os modelos simplificados de simulação (`modelos_simulacao.lib`) ficam na mesma pasta.

---

## 🧭 Tópicos MQTT

Payload sempre **texto cru** (não JSON): é mais simples de mandar pelo MQTT Explorer, pelo celular ou por um `mosquitto_pub`, e não exige parser no ESP32.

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

**Teste rápido pelo terminal** (com o broker no ar):

```bash
mosquitto_sub -h localhost -u nodered -P <senha> -t 'casa/#' -v
mosquitto_pub -h localhost -u nodered -P <senha> -t casa/esp32/cmd/led -m 40
mosquitto_pub -h localhost -u nodered -P <senha> -t casa/esp32/cmd/buzzer -m BEEP
```

---

## 🐳 Broker e Dashboard

A pasta [`broker/`](broker/) sobe o **Mosquitto 2** (sem acesso anônimo, com ACL) e o **Node-RED**:

```bash
cd broker
docker compose run --rm mosquitto mosquitto_passwd -c -b /mosquitto/config/passwd esp32 <senha-esp32>
docker compose run --rm mosquitto mosquitto_passwd -b /mosquitto/config/passwd nodered <senha-nodered>
docker compose up -d
```

- O arquivo `broker/config/passwd` **não é versionado** (está no `.gitignore`).
- A [`acl`](broker/config/acl) deixa o usuário `esp32` só em `casa/esp32/#`.
- No Node-RED (`http://localhost:1880`): **Manage palette → Install → `node-red-dashboard`**, depois **Import** de [`dashboard/flows.json`](dashboard/flows.json). Abra o nó **Mosquitto local**, preencha usuário/senha (`nodered`) e faça o Deploy. O dashboard fica em `http://localhost:1880/ui`.
- Rodando o Node-RED fora do Docker, troque o host do broker de `mosquitto` para `localhost`.

O dashboard tem medidores do LDR e do potenciômetro, estado dos botões, slider do LED, chaves do relé e do buzzer, botão de bip e o status online/offline vindo do LWT. Os widgets usam `passthru = false`: receber o estado retained **não** reenvia comando, o que fecha o anti-eco do lado do dashboard.

---

## 💻 Firmware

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

Toda a lógica fica em C++ puro, **sem `Arduino.h`**, com o tempo entrando como parâmetro. O `.ino` só lê pinos, chama a lógica e fala com a rede. O callback do MQTT apenas valida e aplica o comando; o publish do estado acontece depois, no `loop()`, porque o buffer do PubSubClient é reaproveitado.

**Como gravar:**

1. Arduino IDE com o core **esp32 3.x** e a biblioteca **PubSubClient 2.8**.
2. Copie `secrets_example.h` para `secrets.h` e preencha Wi-Fi e broker (IP do PC, usuário `esp32`).
3. Placa **ESP32 Dev Module**, grave e acompanhe o Serial a 115200.

---

## 🧪 Testes

58 testes automatizados da lógica rodam no PC, sem placa:

```bash
make -C tests            # Linux / macOS / CI
mingw32-make -C tests    # Windows (MSYS2 UCRT64)
```

| Suíte | O que cobre |
|---|---|
| `test_topicos` | montagem dos tópicos, curingas e segmentos inválidos, buffer pequeno |
| `test_roteador` | parse tópico → atuador, payloads válidos/inválidos, faixa, tamanho, bytes binários, payload sem `\0`, eco de `.../state` recusado |
| `test_atuadores` | ON/OFF/TOGGLE, último brilho, BEEP com timer e overflow do `millis()`, máscara de mudança, curva gama |
| `test_anti_eco` | publish só em mudança, falha mantém pendente, invalidação após reconectar |
| `test_banda_morta` | banda, deriva lenta, intervalo mínimo, heartbeat, reinício, overflow do `millis()` |
| `test_leitura` | conversão mV → %, saturação, faixa invertida, filtro EMA |
| `test_debounce` | ruído curto, borda única por pressão |

O **CI (GitHub Actions)** roda a suíte e compila o firmware para ESP32 (`arduino-cli compile --profile ci`) em todo push e pull request.

---

## 🛡️ Segurança e Limitações

- **Credenciais** só em `secrets.h` (ignorado pelo Git); o repositório não contém nenhuma senha real.
- O broker local roda **sem TLS** (porta 1883), pensado para a rede de casa. Para expor fora dela, use TLS (porta 8883) ou um broker gerenciado.
- A sessão MQTT é limpa: comandos enviados com o ESP32 offline se perdem (estado confiável vem dos tópicos `state` retained).
- `mqtt.connect()` do PubSubClient é bloqueante; o `setSocketTimeout(3)` limita o tempo travado quando o broker está fora.

## 🗺️ Status

- [x] Firmware, lógica testável e 58 testes automatizados
- [x] Broker Mosquitto (Docker) com usuário/senha e ACL
- [x] Dashboard Node-RED exportado
- [x] Esquemático LTspice e documentação
- [ ] Montagem do circuito com base no esquemático LTspice
- [ ] Teste manual na placa (queda de Wi-Fi/broker, LWT, heap estável por 1 h)

---

## 👤 Autor

| [<img src="https://github.com/Grolla05.png" width="80"><br>**Felipe Grolla Freitas**](https://github.com/Grolla05) |
| :---: |

<div align="center">

Projeto de portfólio · ESP32 Projects · [Licença MIT](LICENSE)

</div>
