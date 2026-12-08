#include <string.h>

#include "topicos.h"
#include "unity.h"

void setUp() {}
void tearDown() {}

static void test_sensor() {
  char b[topicos::TAM_MAX];
  TEST_ASSERT_TRUE(topicos::sensor(b, sizeof b, "ldr"));
  TEST_ASSERT_EQUAL_STRING("casa/esp32/sensor/ldr", b);
}

static void test_comando_e_estado() {
  char b[topicos::TAM_MAX];
  TEST_ASSERT_TRUE(topicos::comando(b, sizeof b, "led"));
  TEST_ASSERT_EQUAL_STRING("casa/esp32/cmd/led", b);
  TEST_ASSERT_TRUE(topicos::estado(b, sizeof b, "led"));
  TEST_ASSERT_EQUAL_STRING("casa/esp32/led/state", b);
}

static void test_status_e_filtro() {
  char b[topicos::TAM_MAX];
  TEST_ASSERT_TRUE(topicos::status(b, sizeof b));
  TEST_ASSERT_EQUAL_STRING("casa/esp32/status", b);
  TEST_ASSERT_TRUE(topicos::filtroComandos(b, sizeof b));
  TEST_ASSERT_EQUAL_STRING("casa/esp32/cmd/+", b);
}

static void test_estado_nao_casa_com_filtro_de_comandos() {
  // Garantia de desenho: estado fora de cmd/ -> cmd/+ nunca devolve o próprio estado.
  char b[topicos::TAM_MAX];
  topicos::estado(b, sizeof b, "rele");
  TEST_ASSERT_NULL(strstr(b, "/cmd/"));
}

static void test_segmento_invalido() {
  char b[topicos::TAM_MAX] = "lixo";
  TEST_ASSERT_FALSE(topicos::sensor(b, sizeof b, ""));
  TEST_ASSERT_EQUAL_STRING("", b);
  TEST_ASSERT_FALSE(topicos::sensor(b, sizeof b, nullptr));
  TEST_ASSERT_FALSE(topicos::comando(b, sizeof b, "a/b"));
  TEST_ASSERT_FALSE(topicos::comando(b, sizeof b, "+"));
  TEST_ASSERT_FALSE(topicos::estado(b, sizeof b, "#"));
  TEST_ASSERT_FALSE(topicos::segmentoValido("led+"));
  TEST_ASSERT_TRUE(topicos::segmentoValido("btn1"));
}

static void test_buffer_pequeno_trunca_com_falha() {
  char b[10] = "lixo";
  TEST_ASSERT_FALSE(topicos::sensor(b, sizeof b, "ldr"));
  TEST_ASSERT_EQUAL_STRING("", b);
  char exato[22];  // "casa/esp32/sensor/ldr" = 21 + '\0'
  TEST_ASSERT_TRUE(topicos::sensor(exato, sizeof exato, "ldr"));
  char curto[21];
  TEST_ASSERT_FALSE(topicos::sensor(curto, sizeof curto, "ldr"));
  TEST_ASSERT_FALSE(topicos::status(nullptr, 10));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_sensor);
  RUN_TEST(test_comando_e_estado);
  RUN_TEST(test_status_e_filtro);
  RUN_TEST(test_estado_nao_casa_com_filtro_de_comandos);
  RUN_TEST(test_segmento_invalido);
  RUN_TEST(test_buffer_pequeno_trunca_com_falha);
  return UNITY_END();
}
