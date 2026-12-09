# 07 — Solução de problemas

← Anterior: [06 — Testes](06-testes.md) · [Índice](README.md) · Próximo: [09 — Contribuindo](09-contribuindo.md) →

---

**Tabela 1 — Sintoma → causa → solução**

| Sintoma | Causa provável | Solução |
|---|---|---|
| Serial mostra `[mqtt] falhou, rc=5` | Usuário/senha recusados | Confira `MQTT_USUARIO`/`MQTT_SENHA` e o `passwd` do Mosquitto |
| `rc=-2` repetido | Broker inacessível | IP errado em `MQTT_HOST`, firewall do Windows bloqueando a 1883 ou Docker parado |
| `rc=4` ou desconecta logo | Clientes com o mesmo client ID | Cada ESP32 usa `esp32-hub-XXXX` do MAC; não reuse o mesmo ID em outra ferramenta |
| Conecta mas não recebe comandos | ACL bloqueando ou tópico errado | Usuário `esp32` precisa de `casa/esp32/#`; tópico exato `casa/esp32/cmd/led` (minúsculas) |
| `[mqtt] ignorado ...: payload invalido` | Payload fora do formato | Veja os valores aceitos na [visão geral](01-visao-geral.md#3-tópicos) |
| LDR/pot sempre 0 | Pino no ADC2 ou Wi-Fi desligou o ADC | Use GPIO34/35 (ADC1) |
| Sensor publica sem parar | Banda morta pequena ou fio solto | Confira o divisor; aumente `BANDA_PERCENT` |
| Status fica `online` com o ESP32 desligado | LWT só dispara após o keepalive (~22 s) | Espere 1,5× o keepalive (15 s) |
| Relé não arma | Base sem resistor/transistor invertido | Confira E-B-C do 2N2222 e o 1 kΩ na base |
| ESP32 reinicia ao ligar o relé | Pico da bobina ou alimentação fraca | Diodo D2 no sentido certo; cabo USB bom |
| Buzzer só estala | Buzzer ativo no lugar do passivo | Use buzzer passivo |
| Dashboard mostra o slider "pulando" | Widget com `passthru=true` | Importe o `flows.json` original (passthru desligado) |
