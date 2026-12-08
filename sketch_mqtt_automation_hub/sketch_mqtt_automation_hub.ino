/*
 * Central MQTT de Automação — ESP32 + PubSubClient
 * Autor: Felipe Grolla
 *
 * Sensores publicam em casa/esp32/sensor/<nome> (só quando mudam, com banda morta);
 * atuadores assinam casa/esp32/cmd/+ e confirmam em casa/esp32/<atuador>/state (retained).
 * LWT: casa/esp32/status = "offline" (retained); "online" logo após conectar.
 *
 *   GPIO34 (ADC1) <- divisor LDR (LDR no 3V3, 10k no GND)
 *   GPIO35 (ADC1) <- cursor do potenciômetro 10k (pontas em 3V3 e GND)
 *   GPIO25        <- botão 1 (outro lado no GND, INPUT_PULLUP)
 *   GPIO26        <- botão 2 (outro lado no GND, INPUT_PULLUP)
 *   GPIO18        -> 220R -> LED -> GND           (PWM LEDC 5 kHz)
 *   GPIO19        -> 100R -> buzzer passivo -> GND (LEDC 2 kHz)
 *   GPIO23        -> 1k -> base 2N2222 (coletor no relé 5 V + diodo 1N4148, emissor no GND)
 *
 * Regra do projeto: toda a lógica fica em .h/.cpp sem Arduino.h (ver tests/).
 * Este .ino só cuida de pinos, Wi-Fi e MQTT.
 * Credenciais: copie secrets_example.h para secrets.h e preencha.
 */

#include <WiFi.h>
#include <PubSubClient.h>

#include "secrets.h"
#include "anti_eco.h"
#include "atuadores.h"
#include "banda_morta.h"
#include "debounce.h"
#include "leitura.h"
#include "roteador.h"
#include "topicos.h"

// ---------------- Pinos ----------------
const uint8_t PIN_LDR  = 34;  // ADC1: funciona com Wi-Fi ligado (ADC2 não)
const uint8_t PIN_POT  = 35;
const uint8_t PIN_BTN1 = 25;
const uint8_t PIN_BTN2 = 26;
const uint8_t PIN_LED  = 18;
const uint8_t PIN_BUZ  = 19;
const uint8_t PIN_RELE = 23;

// ---------------- Tempos ----------------
#define WIFI_RETRY_MS    10000UL
#define MQTT_RETRY_MS     5000UL
#define AMOSTRA_MS          50UL
#define HEARTBEAT_MS     60000UL
#define INTERVALO_MIN_MS   250UL
#define BANDA_PERCENT        2     // banda morta dos sensores analógicos (%)
#define BIP_MS             200UL

#define FREQ_LED  5000
#define FREQ_BUZ  2000
#define RES_PWM      8

// ---------------- Estado ----------------
WiFiClient   rede;
PubSubClient mqtt(rede);

Atuadores atuadores(BIP_MS);
FiltroEMA filtroLdr(3), filtroPot(3);
PublicadorBandaMorta pubLdr(BANDA_PERCENT, INTERVALO_MIN_MS, HEARTBEAT_MS);
PublicadorBandaMorta pubPot(BANDA_PERCENT, INTERVALO_MIN_MS, HEARTBEAT_MS);
Debounce btn1(40, true), btn2(40, true);
bool btn1Pendente = false, btn2Pendente = false;  // borda ainda não publicada

EstadoPublicado estLed, estBuz, estRele;

char tStatus[topicos::TAM_MAX], tFiltro[topicos::TAM_MAX];
char tLdr[topicos::TAM_MAX], tPot[topicos::TAM_MAX], tBtn1[topicos::TAM_MAX], tBtn2[topicos::TAM_MAX];
char tEstLed[topicos::TAM_MAX], tEstBuz[topicos::TAM_MAX], tEstRele[topicos::TAM_MAX];
char clientId[32];

uint32_t ultimaTentativaWiFi = 0;
uint32_t ultimaTentativaMqtt = 0;
uint32_t ultimaAmostra       = 0;

// ---------------- Atuadores -> pinos ----------------
void aplicarSaidas() {
  ledcWrite(PIN_LED, dutyLed(atuadores.led()));
  ledcWrite(PIN_BUZ, atuadores.buzzer() ? 128 : 0);  // 50 % de duty = tom de 2 kHz
  digitalWrite(PIN_RELE, atuadores.rele() ? HIGH : LOW);
}

// Chamado de dentro de mqtt.loop(). Só valida e aplica: o publish do estado fica
// para o loop (o buffer de topic/payload é do PubSubClient e seria sobrescrito).
void aoReceber(char* topico, byte* payload, unsigned int len) {
  Comando c = roteia(topico, payload, len);
  if (!c.valido) {
    Serial.printf("[mqtt] ignorado %s: %s\n", topico, descricaoErro(c.erro));
    return;
  }
  if (atuadores.aplica(c, millis())) aplicarSaidas();
}

// ---------------- Rede ----------------
void garantirWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  if (ultimaTentativaWiFi != 0 && millis() - ultimaTentativaWiFi < WIFI_RETRY_MS) return;
  ultimaTentativaWiFi = millis();
  Serial.println("[wifi] conectando...");
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_SENHA);
}

void aoConectarMqtt() {
  mqtt.publish(tStatus, "online", true);
  mqtt.subscribe(tFiltro, 1);  // resubscribe a cada reconexão (sessão limpa)
  // Força republicar estado e leituras: o dashboard vê a verdade após a queda.
  estLed.invalida();
  estBuz.invalida();
  estRele.invalida();
  pubLdr.reinicia();
  pubPot.reinicia();
  Serial.printf("[mqtt] conectado como %s, assinando %s\n", clientId, tFiltro);
}

void garantirMqtt() {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;
  if (ultimaTentativaMqtt != 0 && millis() - ultimaTentativaMqtt < MQTT_RETRY_MS) return;
  ultimaTentativaMqtt = millis();
  Serial.printf("[mqtt] conectando em %s:%d...\n", MQTT_HOST, MQTT_PORTA);
  // LWT: se o ESP32 sumir sem DISCONNECT, o broker publica "offline" retained.
  if (mqtt.connect(clientId, MQTT_USUARIO, MQTT_SENHA, tStatus, 1, true, "offline")) {
    aoConectarMqtt();
  } else {
    Serial.printf("[mqtt] falhou, rc=%d\n", mqtt.state());
  }
}

// ---------------- Publicações ----------------
void publicarEstado(Atuador a, EstadoPublicado& est, const char* topico) {
  char payload[8];
  if (!atuadores.formataEstado(a, payload, sizeof payload)) return;
  if (!est.devePublicar(payload)) return;  // anti-eco: só publica o que mudou
  if (mqtt.publish(topico, payload, true)) est.marcaPublicado(payload);
}

void publicarSensor(PublicadorBandaMorta& pub, const char* topico, int32_t valor) {
  if (!pub.devePublicar(valor, millis())) return;
  char payload[8];
  snprintf(payload, sizeof payload, "%ld", (long)valor);
  if (mqtt.publish(topico, payload, true)) pub.marcaPublicado(valor, millis());
}

void publicarBotao(bool& pendente, const Debounce& b, const char* topico) {
  if (!pendente) return;
  // INPUT_PULLUP: estado LOW = apertado -> "1". Evento, não retained.
  if (mqtt.publish(topico, b.estado() ? "0" : "1", false)) pendente = false;
}

// ---------------- Setup / loop ----------------
void montarTopicos() {
  topicos::status(tStatus, sizeof tStatus);
  topicos::filtroComandos(tFiltro, sizeof tFiltro);
  topicos::sensor(tLdr, sizeof tLdr, "ldr");
  topicos::sensor(tPot, sizeof tPot, "pot");
  topicos::sensor(tBtn1, sizeof tBtn1, "btn1");
  topicos::sensor(tBtn2, sizeof tBtn2, "btn2");
  topicos::estado(tEstLed, sizeof tEstLed, nomeAtuador(Atuador::LED));
  topicos::estado(tEstBuz, sizeof tEstBuz, nomeAtuador(Atuador::BUZZER));
  topicos::estado(tEstRele, sizeof tEstRele, nomeAtuador(Atuador::RELE));
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_BTN1, INPUT_PULLUP);
  pinMode(PIN_BTN2, INPUT_PULLUP);
  pinMode(PIN_RELE, OUTPUT);
  digitalWrite(PIN_RELE, LOW);
  ledcAttach(PIN_LED, FREQ_LED, RES_PWM);  // API LEDC do core 3.x
  ledcAttach(PIN_BUZ, FREQ_BUZ, RES_PWM);
  analogSetPinAttenuation(PIN_LDR, ADC_11db);
  analogSetPinAttenuation(PIN_POT, ADC_11db);
  aplicarSaidas();

  montarTopicos();
  snprintf(clientId, sizeof clientId, "esp32-hub-%04X",
           (unsigned)(ESP.getEfuseMac() & 0xFFFF));

  WiFi.mode(WIFI_STA);
  mqtt.setServer(MQTT_HOST, MQTT_PORTA);
  mqtt.setCallback(aoReceber);
  mqtt.setKeepAlive(15);
  mqtt.setSocketTimeout(3);  // connect travado não segura o loop por muito tempo
}

void loop() {
  const uint32_t agora = millis();

  garantirWiFi();
  garantirMqtt();
  mqtt.loop();  // chamar sempre: mantém keepalive e entrega comandos

  if (atuadores.tick(agora)) aplicarSaidas();  // fim do BEEP

  if (btn1.atualiza(digitalRead(PIN_BTN1), agora)) btn1Pendente = true;
  if (btn2.atualiza(digitalRead(PIN_BTN2), agora)) btn2Pendente = true;

  if (agora - ultimaAmostra >= AMOSTRA_MS) {
    ultimaAmostra = agora;
    filtroLdr.atualiza(percentualDeMilivolts(analogReadMilliVolts(PIN_LDR), 150, 3100));
    filtroPot.atualiza(percentualDeMilivolts(analogReadMilliVolts(PIN_POT), 150, 3100));
  }

  if (!mqtt.connected()) return;

  publicarEstado(Atuador::LED, estLed, tEstLed);
  publicarEstado(Atuador::BUZZER, estBuz, tEstBuz);
  publicarEstado(Atuador::RELE, estRele, tEstRele);
  if (filtroLdr.iniciado()) publicarSensor(pubLdr, tLdr, filtroLdr.valor());
  if (filtroPot.iniciado()) publicarSensor(pubPot, tPot, filtroPot.valor());
  publicarBotao(btn1Pendente, btn1, tBtn1);
  publicarBotao(btn2Pendente, btn2, tBtn2);
}
