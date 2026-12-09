# 05 — Build e ambiente

← Anterior: [04 — Arquitetura](04-arquitetura.md) · [Índice](README.md) · Próximo: [06 — Testes](06-testes.md) →

> Compilar, gravar e subir o broker.

---

## 1. Firmware

**Tabela 1 — Versões fixadas (`sketch.yaml`)**

| Item | Versão |
|---|---|
| Core ESP32 (Espressif) | 3.1.1 |
| PubSubClient | 2.8 |
| Placa | ESP32 Dev Module (`esp32:esp32:esp32`) |

1. Arduino IDE → Gerenciador de placas → **esp32** 3.x; Gerenciador de bibliotecas → **PubSubClient** 2.8.
2. Copie `secrets_example.h` para `secrets.h` (ignorado pelo Git) e preencha:
   - `WIFI_SSID` / `WIFI_SENHA` (rede 2,4 GHz)
   - `MQTT_HOST` (IP do PC com o broker), `MQTT_PORTA` (1883), `MQTT_USUARIO` (`esp32`), `MQTT_SENHA`
3. Placa **ESP32 Dev Module**, partição padrão, envie e abra o Serial a 115200.

Pela linha de comando (igual ao CI):

```bash
cp sketch_mqtt_automation_hub/secrets_example.h sketch_mqtt_automation_hub/secrets.h
arduino-cli compile --profile ci sketch_mqtt_automation_hub
```

## 2. Broker Mosquitto + Node-RED (Docker)

A pasta [`broker/`](../broker/) sobe o **Mosquitto 2.0.20** (sem acesso anônimo, com ACL) e o **Node-RED 4.0.9**:

```bash
cd broker
docker compose run --rm mosquitto mosquitto_passwd -c -b /mosquitto/config/passwd esp32 <senha-esp32>
docker compose run --rm mosquitto mosquitto_passwd -b /mosquitto/config/passwd nodered <senha-nodered>
docker compose up -d
```

- `broker/config/passwd` **não é versionado** (está no `.gitignore`).
- A [`acl`](../broker/config/acl) deixa o usuário `esp32` só em `casa/esp32/#`; `nodered` vê `casa/#`.

## 3. Dashboard

1. Abra `http://localhost:1880` → **Manage palette → Install → `node-red-dashboard`**.
2. **Import** de [`dashboard/flows.json`](../dashboard/flows.json).
3. Abra o nó **Mosquitto local**, preencha usuário/senha (`nodered`) e faça o **Deploy**.
4. Dashboard em `http://localhost:1880/ui`.

Rodando o Node-RED fora do Docker, troque o host do broker de `mosquitto` para `localhost`.

## 4. Teste rápido pelo terminal

```bash
mosquitto_sub -h localhost -u nodered -P <senha> -t 'casa/#' -v
mosquitto_pub -h localhost -u nodered -P <senha> -t casa/esp32/cmd/led -m 40
mosquitto_pub -h localhost -u nodered -P <senha> -t casa/esp32/cmd/buzzer -m BEEP
```

## 5. Segurança

- Credenciais só em `secrets.h`; o repositório não tem nenhuma senha real.
- O broker local roda **sem TLS** (porta 1883), pensado para a rede de casa. Para expor fora dela, use TLS (8883) ou um broker gerenciado.
