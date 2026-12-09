<div align="center">

<img src="docs/prints/esquematico.png" alt="Esquemático da Central MQTT de Automação" width="720">

# Central MQTT de Automação

**ESP32 como nó de automação residencial: sensores publicam, atuadores obedecem, tudo por MQTT com broker próprio, LWT e dashboard no Node-RED.**

[![CI](https://github.com/Grolla05/ESP32-MQTT-Automation-Hub/actions/workflows/ci.yml/badge.svg)](https://github.com/Grolla05/ESP32-MQTT-Automation-Hub/actions/workflows/ci.yml)
![ESP32](https://img.shields.io/badge/placa-ESP32-red)
![Arduino](https://img.shields.io/badge/framework-Arduino%20(C%2B%2B)-teal)
![LTspice](https://img.shields.io/badge/esquem%C3%A1tico-LTspice-blue)
[![Licença MIT](https://img.shields.io/badge/licen%C3%A7a-MIT-green)](LICENSE)

[**🔌 Esquemático**](Esquemático/mqtt_automation_hub.asc) · [**📖 Documentação**](docs/README.md) · [**🛠️ Guia de montagem**](docs/02-guia-de-montagem.md)

</div>

---

## 👋 Bem-vindo

A **Central MQTT de Automação** transforma um ESP32 em um nó de automação no padrão de mercado para IoT: **publish/subscribe**. Um LDR, um potenciômetro e dois botões publicam leituras; um LED com PWM, um buzzer e um relé acionado por transistor recebem comandos e confirmam o próprio estado. O broker é um Mosquitto local com usuário e senha, e o dashboard é um fluxo Node-RED pronto para importar. É o projeto #14 do roadmap **ESP32 Projects**.

## 📸 Telas

| Esquemático (LTspice) | Dashboard Node-RED (ilustração) |
| :---: | :---: |
| ![Esquemático](docs/prints/esquematico.png) | ![Dashboard Node-RED](docs/prints/dashboard.png) |

> Todos os prints estão em [docs/prints/](docs/prints/). Fotos da montagem real ficam em [circuit_images/](circuit_images/) (pendente).

## ✨ Destaques

- Árvore de tópicos `casa/esp32/...` com sensores, comandos, estados `retained` e status
- **LWT**: `casa/esp32/status` vira `offline` sozinho se o ESP32 cair; `online` ao conectar
- Reconexão não bloqueante de Wi-Fi e MQTT, com **resubscribe** e republicação do estado
- **Banda morta** nos sensores: só publica quando a leitura muda de verdade
- **Anti-eco** em três camadas para comando e estado nunca entrarem em loop
- Mosquitto + Node-RED em um `docker compose up`, e **58 testes Unity** da lógica rodando no PC

## 🚀 Começar

**Montar:** siga o esquemático bloco a bloco na protoboard, com o passo a passo em [docs/02-guia-de-montagem.md](docs/02-guia-de-montagem.md).

**Gravar:** copie `sketch_mqtt_automation_hub/secrets_example.h` para `secrets.h`, abra `sketch_mqtt_automation_hub/sketch_mqtt_automation_hub.ino` no Arduino IDE (placa *ESP32 Dev Module*, core 3.x) e envie. Bibliotecas, versões e o broker em Docker estão em [docs/05-build-e-ambiente.md](docs/05-build-e-ambiente.md).

**Testar no PC:** `make -C tests` (Linux/CI) ou `mingw32-make -C tests` (Windows/MSYS2).

## 📚 Documentação

Toda a parte técnica está em [**docs/**](docs/README.md): [visão geral](docs/01-visao-geral.md), [guia de montagem](docs/02-guia-de-montagem.md), [hardware e esquemático](docs/03-hardware-e-esquematico.md), [arquitetura do firmware](docs/04-arquitetura.md), [build e ambiente](docs/05-build-e-ambiente.md), [testes](docs/06-testes.md), [solução de problemas](docs/07-solucao-de-problemas.md) e [como contribuir](docs/09-contribuindo.md).

## 👥 Autor

| [<img src="https://github.com/Grolla05.png" width="80"><br>**Felipe Grolla Freitas**](https://github.com/Grolla05) |
| :---: |

<div align="center">

Parte do portfólio **ESP32 Projects** · [Licença MIT](LICENSE)

</div>
