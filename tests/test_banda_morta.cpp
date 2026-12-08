#include "banda_morta.h"
#include "unity.h"

void setUp() {}
void tearDown() {}

static void test_primeira_leitura_publica() {
  PublicadorBandaMorta p(3, 200);
  TEST_ASSERT_FALSE(p.temValor());
  TEST_ASSERT_TRUE(p.devePublicar(50, 0));
}

static void test_dentro_da_banda_nao_publica() {
  PublicadorBandaMorta p(3, 0);
  p.marcaPublicado(50, 0);
  TEST_ASSERT_FALSE(p.devePublicar(52, 1000));
  TEST_ASSERT_FALSE(p.devePublicar(48, 1000));
  TEST_ASSERT_FALSE(p.devePublicar(50, 1000));
}

static void test_na_borda_da_banda_publica() {
  PublicadorBandaMorta p(3, 0);
  p.marcaPublicado(50, 0);
  TEST_ASSERT_TRUE(p.devePublicar(53, 1));
  TEST_ASSERT_TRUE(p.devePublicar(47, 1));
}

static void test_deriva_lenta_acumula_contra_ultimo_enviado() {
  PublicadorBandaMorta p(3, 0);
  p.marcaPublicado(50, 0);
  TEST_ASSERT_FALSE(p.devePublicar(51, 10));
  TEST_ASSERT_FALSE(p.devePublicar(52, 20));
  TEST_ASSERT_TRUE(p.devePublicar(53, 30));  // referência é 50, não 52
}

static void test_intervalo_minimo_segura_rajada() {
  PublicadorBandaMorta p(1, 200);
  p.marcaPublicado(0, 1000);
  TEST_ASSERT_FALSE(p.devePublicar(90, 1100));
  TEST_ASSERT_TRUE(p.devePublicar(90, 1200));
}

static void test_heartbeat_reenvia_parado() {
  PublicadorBandaMorta p(5, 100, 60000);
  p.marcaPublicado(20, 0);
  TEST_ASSERT_FALSE(p.devePublicar(20, 59999));
  TEST_ASSERT_TRUE(p.devePublicar(20, 60000));
}

static void test_sem_heartbeat_nunca_reenvia_parado() {
  PublicadorBandaMorta p(5, 100, 0);
  p.marcaPublicado(20, 0);
  TEST_ASSERT_FALSE(p.devePublicar(20, 4000000000u));
}

static void test_reinicia_forca_publicar() {
  PublicadorBandaMorta p(5, 100);
  p.marcaPublicado(20, 0);
  p.reinicia();
  TEST_ASSERT_TRUE(p.devePublicar(20, 1));  // ignora intervalo mínimo
}

static void test_overflow_do_millis() {
  PublicadorBandaMorta p(3, 200);
  p.marcaPublicado(10, 0xFFFFFF80u);
  TEST_ASSERT_FALSE(p.devePublicar(90, 0x00000010u));  // só 144 ms depois
  TEST_ASSERT_TRUE(p.devePublicar(90, 0x00000050u));   // 208 ms depois
}

static void test_banda_zero_publica_qualquer_mudanca_mas_nao_repetido() {
  PublicadorBandaMorta p(0, 0);
  p.marcaPublicado(1, 0);
  TEST_ASSERT_FALSE(p.devePublicar(1, 10));
  TEST_ASSERT_TRUE(p.devePublicar(2, 10));
}

static void test_banda_negativa_vira_absoluta_e_extremos() {
  PublicadorBandaMorta p(-3, 0);
  p.marcaPublicado(INT32_MIN, 0);
  TEST_ASSERT_TRUE(p.devePublicar(INT32_MAX, 1));  // sem overflow no delta
  p.marcaPublicado(10, 2);
  TEST_ASSERT_FALSE(p.devePublicar(12, 3));
  TEST_ASSERT_EQUAL_INT32(10, p.ultimoValor());
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_primeira_leitura_publica);
  RUN_TEST(test_dentro_da_banda_nao_publica);
  RUN_TEST(test_na_borda_da_banda_publica);
  RUN_TEST(test_deriva_lenta_acumula_contra_ultimo_enviado);
  RUN_TEST(test_intervalo_minimo_segura_rajada);
  RUN_TEST(test_heartbeat_reenvia_parado);
  RUN_TEST(test_sem_heartbeat_nunca_reenvia_parado);
  RUN_TEST(test_reinicia_forca_publicar);
  RUN_TEST(test_overflow_do_millis);
  RUN_TEST(test_banda_zero_publica_qualquer_mudanca_mas_nao_repetido);
  RUN_TEST(test_banda_negativa_vira_absoluta_e_extremos);
  return UNITY_END();
}
