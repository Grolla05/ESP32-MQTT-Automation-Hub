#include <string.h>

#include "atuadores.h"
#include "unity.h"

void setUp() {}
void tearDown() {}

static Comando c(const char* topico, const char* payload) {
  return roteia(topico, (const uint8_t*)payload, strlen(payload));
}
#define LED(p) c("casa/esp32/cmd/led", p)
#define BUZ(p) c("casa/esp32/cmd/buzzer", p)
#define RELE(p) c("casa/esp32/cmd/rele", p)

static void test_inicia_tudo_desligado() {
  Atuadores a;
  TEST_ASSERT_EQUAL_UINT8(0, a.led());
  TEST_ASSERT_FALSE(a.buzzer());
  TEST_ASSERT_FALSE(a.rele());
}

static void test_led_define_e_mesmo_valor_nao_muda() {
  Atuadores a;
  TEST_ASSERT_EQUAL_UINT8(Atuadores::MUDOU_LED, a.aplica(LED("60"), 0));
  TEST_ASSERT_EQUAL_UINT8(60, a.led());
  TEST_ASSERT_EQUAL_UINT8(0, a.aplica(LED("60"), 10));  // anti-eco: sem mudança, sem publish
}

static void test_led_on_restaura_ultimo_brilho() {
  Atuadores a;
  TEST_ASSERT_EQUAL_UINT8(Atuadores::MUDOU_LED, a.aplica(LED("ON"), 0));
  TEST_ASSERT_EQUAL_UINT8(100, a.led());  // padrão
  a.aplica(LED("30"), 0);
  a.aplica(LED("OFF"), 0);
  TEST_ASSERT_EQUAL_UINT8(0, a.led());
  a.aplica(LED("ON"), 0);
  TEST_ASSERT_EQUAL_UINT8(30, a.led());
  a.aplica(LED("0"), 0);  // brilho 0 não vira "último brilho"
  a.aplica(LED("TOGGLE"), 0);
  TEST_ASSERT_EQUAL_UINT8(30, a.led());
  a.aplica(LED("TOGGLE"), 0);
  TEST_ASSERT_EQUAL_UINT8(0, a.led());
}

static void test_rele_liga_desliga_alterna() {
  Atuadores a;
  TEST_ASSERT_EQUAL_UINT8(Atuadores::MUDOU_RELE, a.aplica(RELE("ON"), 0));
  TEST_ASSERT_TRUE(a.rele());
  TEST_ASSERT_EQUAL_UINT8(0, a.aplica(RELE("1"), 0));
  TEST_ASSERT_EQUAL_UINT8(Atuadores::MUDOU_RELE, a.aplica(RELE("TOGGLE"), 0));
  TEST_ASSERT_FALSE(a.rele());
  TEST_ASSERT_EQUAL_UINT8(0, a.aplica(RELE("OFF"), 0));
}

static void test_comando_invalido_nao_mexe() {
  Atuadores a;
  a.aplica(RELE("ON"), 0);
  TEST_ASSERT_EQUAL_UINT8(0, a.aplica(RELE("talvez"), 0));
  TEST_ASSERT_EQUAL_UINT8(0, a.aplica(c("casa/esp32/rele/state", "OFF"), 0));
  TEST_ASSERT_TRUE(a.rele());
}

static void test_bip_desliga_sozinho() {
  Atuadores a(200);
  TEST_ASSERT_EQUAL_UINT8(Atuadores::MUDOU_BUZZER, a.aplica(BUZ("BEEP"), 1000));
  TEST_ASSERT_TRUE(a.buzzer());
  TEST_ASSERT_EQUAL_UINT8(0, a.tick(1199));
  TEST_ASSERT_TRUE(a.buzzer());
  TEST_ASSERT_EQUAL_UINT8(Atuadores::MUDOU_BUZZER, a.tick(1200));
  TEST_ASSERT_FALSE(a.buzzer());
  TEST_ASSERT_EQUAL_UINT8(0, a.tick(5000));
}

static void test_bip_atravessa_overflow_do_millis() {
  Atuadores a(200);
  a.aplica(BUZ("BEEP"), 0xFFFFFF80u);
  TEST_ASSERT_EQUAL_UINT8(0, a.tick(0x00000010u));  // 144 ms
  TEST_ASSERT_EQUAL_UINT8(Atuadores::MUDOU_BUZZER, a.tick(0x00000050u));  // 208 ms depois
}

static void test_on_explicito_cancela_bip() {
  Atuadores a(200);
  a.aplica(BUZ("BEEP"), 0);
  TEST_ASSERT_EQUAL_UINT8(0, a.aplica(BUZ("ON"), 50));  // já estava ligado
  TEST_ASSERT_FALSE(a.bipAtivo());
  TEST_ASSERT_EQUAL_UINT8(0, a.tick(1000));
  TEST_ASSERT_TRUE(a.buzzer());
}

static void test_bip_com_buzzer_ja_ligado_desliga_no_fim() {
  Atuadores a(200);
  a.aplica(BUZ("ON"), 0);
  TEST_ASSERT_EQUAL_UINT8(0, a.aplica(BUZ("BEEP"), 100));
  TEST_ASSERT_EQUAL_UINT8(Atuadores::MUDOU_BUZZER, a.tick(300));
  TEST_ASSERT_FALSE(a.buzzer());
}

static void test_formata_estado() {
  Atuadores a;
  char b[8];
  a.aplica(LED("7"), 0);
  a.aplica(RELE("ON"), 0);
  TEST_ASSERT_TRUE(a.formataEstado(Atuador::LED, b, sizeof b));
  TEST_ASSERT_EQUAL_STRING("7", b);
  TEST_ASSERT_TRUE(a.formataEstado(Atuador::RELE, b, sizeof b));
  TEST_ASSERT_EQUAL_STRING("ON", b);
  TEST_ASSERT_TRUE(a.formataEstado(Atuador::BUZZER, b, sizeof b));
  TEST_ASSERT_EQUAL_STRING("OFF", b);
  TEST_ASSERT_FALSE(a.formataEstado(Atuador::NENHUM, b, sizeof b));
  char pequeno[2];
  TEST_ASSERT_FALSE(a.formataEstado(Atuador::BUZZER, pequeno, sizeof pequeno));
}

static void test_duty_gama() {
  TEST_ASSERT_EQUAL_UINT8(0, dutyLed(0));
  TEST_ASSERT_EQUAL_UINT8(255, dutyLed(100));
  TEST_ASSERT_EQUAL_UINT8(255, dutyLed(150));
  TEST_ASSERT_EQUAL_UINT8(64, dutyLed(50));  // 0,25 * 255 = 63,75
  TEST_ASSERT_EQUAL_UINT8(3, dutyLed(10));
  for (int p = 1; p <= 100; ++p) TEST_ASSERT_TRUE(dutyLed((uint8_t)p) >= dutyLed((uint8_t)(p - 1)));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_inicia_tudo_desligado);
  RUN_TEST(test_led_define_e_mesmo_valor_nao_muda);
  RUN_TEST(test_led_on_restaura_ultimo_brilho);
  RUN_TEST(test_rele_liga_desliga_alterna);
  RUN_TEST(test_comando_invalido_nao_mexe);
  RUN_TEST(test_bip_desliga_sozinho);
  RUN_TEST(test_bip_atravessa_overflow_do_millis);
  RUN_TEST(test_on_explicito_cancela_bip);
  RUN_TEST(test_bip_com_buzzer_ja_ligado_desliga_no_fim);
  RUN_TEST(test_formata_estado);
  RUN_TEST(test_duty_gama);
  return UNITY_END();
}
