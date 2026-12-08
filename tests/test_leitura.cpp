#include "leitura.h"
#include "unity.h"

void setUp() {}
void tearDown() {}

static void test_percentual_faixa_normal() {
  TEST_ASSERT_EQUAL_UINT8(0, percentualDeMilivolts(0, 0, 3300));
  TEST_ASSERT_EQUAL_UINT8(50, percentualDeMilivolts(1650, 0, 3300));
  TEST_ASSERT_EQUAL_UINT8(100, percentualDeMilivolts(3300, 0, 3300));
}

static void test_percentual_satura_fora_da_faixa() {
  TEST_ASSERT_EQUAL_UINT8(0, percentualDeMilivolts(50, 150, 3100));
  TEST_ASSERT_EQUAL_UINT8(100, percentualDeMilivolts(3300, 150, 3100));
}

static void test_percentual_arredonda() {
  TEST_ASSERT_EQUAL_UINT8(1, percentualDeMilivolts(17, 0, 3300));   // 0,52 %
  TEST_ASSERT_EQUAL_UINT8(0, percentualDeMilivolts(16, 0, 3300));   // 0,48 %
}

static void test_percentual_faixa_invertida() {
  TEST_ASSERT_EQUAL_UINT8(100, percentualDeMilivolts(0, 3300, 0));
  TEST_ASSERT_EQUAL_UINT8(0, percentualDeMilivolts(3300, 3300, 0));
  TEST_ASSERT_EQUAL_UINT8(25, percentualDeMilivolts(2475, 3300, 0));
}

static void test_percentual_faixa_degenerada() {
  TEST_ASSERT_EQUAL_UINT8(0, percentualDeMilivolts(100, 1000, 1000));
  TEST_ASSERT_EQUAL_UINT8(100, percentualDeMilivolts(1000, 1000, 1000));
}

static void test_ema_primeira_amostra_direto() {
  FiltroEMA f(3);
  TEST_ASSERT_FALSE(f.iniciado());
  TEST_ASSERT_EQUAL_INT32(2000, f.atualiza(2000));
  TEST_ASSERT_TRUE(f.iniciado());
}

static void test_ema_converge_e_suaviza_pico() {
  FiltroEMA f(3);
  f.atualiza(1000);
  const int32_t aposPico = f.atualiza(1800);
  TEST_ASSERT_EQUAL_INT32(1100, aposPico);  // 1000 + 800/8
  for (int i = 0; i < 200; ++i) f.atualiza(1800);
  TEST_ASSERT_INT32_WITHIN(1, 1800, f.valor());
}

static void test_ema_shift_zero_sem_filtro() {
  FiltroEMA f(0);
  f.atualiza(10);
  TEST_ASSERT_EQUAL_INT32(500, f.atualiza(500));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_percentual_faixa_normal);
  RUN_TEST(test_percentual_satura_fora_da_faixa);
  RUN_TEST(test_percentual_arredonda);
  RUN_TEST(test_percentual_faixa_invertida);
  RUN_TEST(test_percentual_faixa_degenerada);
  RUN_TEST(test_ema_primeira_amostra_direto);
  RUN_TEST(test_ema_converge_e_suaviza_pico);
  RUN_TEST(test_ema_shift_zero_sem_filtro);
  return UNITY_END();
}
