#include "anti_eco.h"
#include "unity.h"

void setUp() {}
void tearDown() {}

static void test_primeiro_publish_sempre_passa() {
  EstadoPublicado e;
  TEST_ASSERT_FALSE(e.conhecido());
  TEST_ASSERT_TRUE(e.devePublicar("OFF"));
}

static void test_mesmo_payload_nao_republica() {
  EstadoPublicado e;
  e.marcaPublicado("ON");
  TEST_ASSERT_FALSE(e.devePublicar("ON"));
  TEST_ASSERT_TRUE(e.devePublicar("OFF"));
}

static void test_falha_no_publish_mantem_pendente() {
  EstadoPublicado e;
  e.marcaPublicado("10");
  TEST_ASSERT_TRUE(e.devePublicar("20"));
  // publish falhou -> não marca -> continua pendente no próximo loop
  TEST_ASSERT_TRUE(e.devePublicar("20"));
}

static void test_invalida_apos_reconectar() {
  EstadoPublicado e;
  e.marcaPublicado("55");
  e.invalida();
  TEST_ASSERT_TRUE(e.devePublicar("55"));
}

static void test_payload_nulo_e_longo() {
  EstadoPublicado e;
  TEST_ASSERT_FALSE(e.devePublicar(nullptr));
  e.marcaPublicado(nullptr);
  TEST_ASSERT_FALSE(e.conhecido());
  e.marcaPublicado("0123456789012345678901234567890");  // > TAM: guarda truncado sem estourar
  TEST_ASSERT_TRUE(e.conhecido());
  TEST_ASSERT_FALSE(e.devePublicar("01234567890123456789012"));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_primeiro_publish_sempre_passa);
  RUN_TEST(test_mesmo_payload_nao_republica);
  RUN_TEST(test_falha_no_publish_mantem_pendente);
  RUN_TEST(test_invalida_apos_reconectar);
  RUN_TEST(test_payload_nulo_e_longo);
  return UNITY_END();
}
