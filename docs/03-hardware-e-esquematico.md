# 03 — Hardware e esquemático

← Anterior: [02 — Guia de montagem](02-guia-de-montagem.md) · [Índice](README.md) · Próximo: [04 — Arquitetura](04-arquitetura.md) →

> O porquê de cada bloco do circuito.

---

![Esquemático](prints/esquematico.png)

**Figura 1 — Esquemático (`Esquemático/mqtt_automation_hub.asc`)**

O desenho segue da esquerda para a direita: alimentação → sensores → ESP32 → atuadores. Nomes de rede iguais (`LDR`, `POT`, `BTN1`, `LED_PWM`, `BUZZER`, `RELE`...) são o mesmo fio; o triângulo é o GND comum.

## 1. Blocos

**Tabela 1 — Blocos do esquemático**

| Módulo | O que faz | Detalhe |
|---|---|---|
| 1 — Alimentação | `V1` = 5 V do USB | Só existe na simulação |
| 2 — LDR | Divisor LDR1 (topo) + R1 10 kΩ | Mais luz → LDR menor → mais tensão no GPIO34 |
| 3 — Potenciômetro | RV1A + RV1B = pot 10 kΩ | Cursor no GPIO35 |
| 4 — Botões | SW1/SW2 para o GND | Pull-up interno (~45 kΩ) |
| 5 — ESP32 | Bloco só com os pinos usados | Símbolo próprio `ESP32_MQTT.asy` |
| 6 — LED | R2 220 Ω + LED | PWM 5 kHz |
| 7 — Buzzer | R3 100 Ω + buzzer (BZ1) | Tom de 2 kHz |
| 8 — Relé | R4 1 kΩ + Q1 2N2222 + bobina (RL1+L1) + D2 | Transistor como chave |

## 2. Cálculos

- **LDR:** LDR ~1 kΩ no claro e ~100 kΩ no escuro. Com 10 kΩ embaixo: claro ≈ 3,3 × 10/11 = **3,0 V**; escuro ≈ 3,3 × 10/110 = **0,3 V**. O firmware mapeia 150–3100 mV para 0–100 %.
- **LED:** (3,3 V − 2,0 V) / 220 Ω ≈ **6 mA**, dentro do limite do GPIO.
- **Buzzer:** 100 Ω limita o pico a ~23 mA com buzzer de ~42 Ω.
- **Relé:** bobina 5 V / 70 Ω ≈ **71 mA** (acima do que um GPIO aguenta, por isso o transistor). Base: (3,3 − 0,7) / 1 kΩ ≈ **2,6 mA**; com ganho mínimo ~50 do 2N2222, dá até 130 mA de coletor: satura com folga.
- **Diodo de roda livre:** ao desligar, a bobina gera um pico de tensão reversa; D2 dá caminho para essa corrente e protege o transistor.

## 3. Regras do ESP32 aplicadas

- **ADC2 morre com Wi-Fi ligado** → LDR e potenciômetro no ADC1 (GPIO34/35).
- GPIO34–39 são só entrada e sem pull-up: por isso os botões estão no 25/26.
- Strapping pins (0, 2, 12, 15) não são usados.
- Leituras com `analogReadMilliVolts()` (calibração de fábrica), não `analogRead()` cru.

## 4. Simular no LTspice

1. Abra `Esquemático/mqtt_automation_hub.asc` (os `.asy` e `modelos_simulacao.lib` estão na mesma pasta).
2. Rode a simulação (`.tran 0 40m 0 10u` já está no desenho).
3. Plote `I(D1)` (PWM do LED), `I(R3)` (buzzer a 2 kHz), `I(L1)` (bobina liga aos 10 ms) e `V(LDR)`.

O modelo do ESP32 é simplificado: regulador de 3,3 V, entradas em alta impedância e saídas como fontes pulsadas simulando o firmware.
