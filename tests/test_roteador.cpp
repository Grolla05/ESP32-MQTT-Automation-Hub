#include <string.h>

#include "roteador.h"
#include "unity.h"

void setUp() {}
void tearDown() {}

static Comando cmd(const char* topico, const char* payload) {
  return roteia(topico, (const uint8_t*)payload, strlen(payload));
}

static void test_led_numero() {
  Comando c = cmd("casa/esp32/cmd/led", "75");
  TEST_ASSERT_TRUE(c.valido);
  TEST_ASSERT_EQUAL(Atuador::LED, c.alvo);
  TEST_ASSERT_EQUAL(Acao::DEFINIR, c.acao);
  TEST_ASSERT_EQUAL_UINT8(75, c.valor);
}

static void test_led_limites() {
  TEST_ASSERT_EQUAL_UINT8(0, cmd("casa/esp32/cmd/led", "0").valor);
  TEST_ASSERT_TRUE(cmd("casa/esp32/cmd/led", "100").valido);
  Comando c = cmd("casa/esp32/cmd/led", "101");
  TEST_ASSERT_FALSE(c.valido);
  TEST_ASSERT_EQUAL(ErroComando::FORA_DA_FAIXA, c.erro);
  TEST_ASSERT_EQUAL(ErroComando::FORA_DA_FAIXA, cmd("casa/esp32/cmd/led", "99999999").erro);
}

static void test_led_texto() {
  TEST_ASSERT_EQUAL(Acao::LIGAR, cmd("casa/esp32/cmd/led", "on").acao);
  TEST_ASSERT_EQUAL(Acao::DESLIGAR, cmd("casa/esp32/cmd/led", "OFF").acao);
  TEST_ASSERT_EQUAL(Acao::ALTERNAR, cmd("casa/esp32/cmd/led", "Toggle").acao);
}

static void test_led_invalido() {
  TEST_ASSERT_EQUAL(ErroComando::PAYLOAD_INVALIDO, cmd("casa/esp32/cmd/led", "-5").erro);
  TEST_ASSERT_EQUAL(ErroComando::PAYLOAD_INVALIDO, cmd("casa/esp32/cmd/led", "5.5").erro);
  TEST_ASSERT_EQUAL(ErroComando::PAYLOAD_INVALIDO, cmd("casa/esp32/cmd/led", "BEEP").erro);
  TEST_ASSERT_EQUAL(ErroComando::PAYLOAD_INVALIDO, cmd("casa/esp32/cmd/led", "{\"v\":1}").erro);
}

static void test_espacos_e_quebra_de_linha_nas_pontas() {
  Comando c = cmd("casa/esp32/cmd/led", "  42\r\n");
  TEST_ASSERT_TRUE(c.valido);
  TEST_ASSERT_EQUAL_UINT8(42, c.valor);
  TEST_ASSERT_EQUAL(ErroComando::PAYLOAD_INVALIDO, cmd("casa/esp32/cmd/led", "4 2").erro);
}

static void test_payload_nao_terminado_em_zero() {
  // PubSubClient entrega o buffer sem '\0': só os len primeiros bytes contam.
  const uint8_t buf[] = {'O', 'N', 'X', 'X'};
  Comando c = roteia("casa/esp32/cmd/rele", buf, 2);
  TEST_ASSERT_TRUE(c.valido);
  TEST_ASSERT_EQUAL(Acao::LIGAR, c.acao);
}

static void test_payload_vazio_longo_binario() {
  TEST_ASSERT_EQUAL(ErroComando::PAYLOAD_VAZIO, cmd("casa/esp32/cmd/rele", "").erro);
  TEST_ASSERT_EQUAL(ErroComando::PAYLOAD_VAZIO, cmd("casa/esp32/cmd/rele", "   ").erro);
  TEST_ASSERT_EQUAL(ErroComando::PAYLOAD_VAZIO, roteia("casa/esp32/cmd/rele", nullptr, 4).erro);
  TEST_ASSERT_EQUAL(ErroComando::PAYLOAD_LONGO,
                    cmd("casa/esp32/cmd/rele", "ONONONONONONONONON").erro);
  const uint8_t bin[] = {'O', 0, 'N'};
  TEST_ASSERT_EQUAL(ErroComando::PAYLOAD_INVALIDO, roteia("casa/esp32/cmd/rele", bin, 3).erro);
  const uint8_t utf8[] = {0xC3, 0xA9};
  TEST_ASSERT_EQUAL(ErroComando::PAYLOAD_INVALIDO, roteia("casa/esp32/cmd/rele", utf8, 2).erro);
}

static void test_rele() {
  TEST_ASSERT_EQUAL(Acao::LIGAR, cmd("casa/esp32/cmd/rele", "1").acao);
  TEST_ASSERT_EQUAL(Acao::DESLIGAR, cmd("casa/esp32/cmd/rele", "0").acao);
  TEST_ASSERT_EQUAL(Acao::ALTERNAR, cmd("casa/esp32/cmd/rele", "TOGGLE").acao);
  TEST_ASSERT_EQUAL(Atuador::RELE, cmd("casa/esp32/cmd/rele", "ON").alvo);
  TEST_ASSERT_FALSE(cmd("casa/esp32/cmd/rele", "BEEP").valido);
  TEST_ASSERT_FALSE(cmd("casa/esp32/cmd/rele", "50").valido);
}

static void test_buzzer() {
  TEST_ASSERT_EQUAL(Acao::BIP, cmd("casa/esp32/cmd/buzzer", "beep").acao);
  TEST_ASSERT_EQUAL(Acao::BIP, cmd("casa/esp32/cmd/buzzer", "BIP").acao);
  TEST_ASSERT_EQUAL(Acao::LIGAR, cmd("casa/esp32/cmd/buzzer", "ON").acao);
  TEST_ASSERT_EQUAL(Atuador::BUZZER, cmd("casa/esp32/cmd/buzzer", "0").alvo);
}

static void test_topico_fora_de_cmd_e_eco() {
  // Anti-eco: o próprio estado nunca vira comando, mesmo se chegar (ex.: assinatura #).
  TEST_ASSERT_EQUAL(ErroComando::TOPICO_FORA, cmd("casa/esp32/led/state", "50").erro);
  TEST_ASSERT_EQUAL(ErroComando::TOPICO_FORA, cmd("casa/esp32/cmd/led/state", "50").erro);
  TEST_ASSERT_EQUAL(ErroComando::TOPICO_FORA, cmd("casa/esp32/sensor/ldr", "50").erro);
  TEST_ASSERT_EQUAL(ErroComando::TOPICO_FORA, cmd("casa/esp32/cmd/", "50").erro);
  TEST_ASSERT_EQUAL(ErroComando::TOPICO_FORA, cmd("casa/esp32/cmdx/led", "50").erro);
  TEST_ASSERT_EQUAL(ErroComando::TOPICO_FORA, cmd("outra/esp32/cmd/led", "50").erro);
  TEST_ASSERT_EQUAL(ErroComando::TOPICO_FORA, cmd("casa/esp32x/cmd/led", "50").erro);
  TEST_ASSERT_EQUAL(ErroComando::TOPICO_FORA, roteia(nullptr, (const uint8_t*)"1", 1).erro);
}

static void test_atuador_desconhecido_e_maiusculas_no_topico() {
  TEST_ASSERT_EQUAL(ErroComando::ATUADOR_DESCONHECIDO, cmd("casa/esp32/cmd/motor", "ON").erro);
  // Tópico MQTT diferencia maiúsculas: LED != led.
  TEST_ASSERT_EQUAL(ErroComando::ATUADOR_DESCONHECIDO, cmd("casa/esp32/cmd/LED", "ON").erro);
}

static void test_nomes() {
  TEST_ASSERT_EQUAL_STRING("led", nomeAtuador(Atuador::LED));
  TEST_ASSERT_EQUAL_STRING("buzzer", nomeAtuador(Atuador::BUZZER));
  TEST_ASSERT_EQUAL_STRING("rele", nomeAtuador(Atuador::RELE));
  TEST_ASSERT_NULL(nomeAtuador(Atuador::NENHUM));
  TEST_ASSERT_EQUAL_STRING("ok", descricaoErro(ErroComando::NENHUM));
  TEST_ASSERT_EQUAL_STRING("payload vazio", descricaoErro(ErroComando::PAYLOAD_VAZIO));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_led_numero);
  RUN_TEST(test_led_limites);
  RUN_TEST(test_led_texto);
  RUN_TEST(test_led_invalido);
  RUN_TEST(test_espacos_e_quebra_de_linha_nas_pontas);
  RUN_TEST(test_payload_nao_terminado_em_zero);
  RUN_TEST(test_payload_vazio_longo_binario);
  RUN_TEST(test_rele);
  RUN_TEST(test_buzzer);
  RUN_TEST(test_topico_fora_de_cmd_e_eco);
  RUN_TEST(test_atuador_desconhecido_e_maiusculas_no_topico);
  RUN_TEST(test_nomes);
  return UNITY_END();
}
