#pragma once
// Roteador de comandos MQTT em C++ puro (sem Arduino.h): testável no host.
// Recebe tópico + payload crus do callback do PubSubClient (payload NÃO termina em '\0')
// e devolve um Comando validado. Nada é executado aqui.
//
// Payloads aceitos (texto, sem diferenciar maiúsculas, espaços/\r\n nas pontas ignorados):
//   cmd/led     "0".."100" (brilho %), "ON" (volta ao último brilho), "OFF", "TOGGLE"
//   cmd/buzzer  "ON"/"1", "OFF"/"0", "TOGGLE", "BEEP"/"BIP" (toque curto)
//   cmd/rele    "ON"/"1", "OFF"/"0", "TOGGLE"
#include <stddef.h>
#include <stdint.h>

enum class Atuador : uint8_t { LED, BUZZER, RELE, NENHUM };
enum class Acao : uint8_t { DEFINIR, LIGAR, DESLIGAR, ALTERNAR, BIP };
enum class ErroComando : uint8_t {
  NENHUM,
  TOPICO_FORA,           // não é exatamente casa/esp32/cmd/<algo> (ex.: .../state = eco)
  ATUADOR_DESCONHECIDO,  // casa/esp32/cmd/xyz
  PAYLOAD_VAZIO,
  PAYLOAD_LONGO,
  PAYLOAD_INVALIDO,
  FORA_DA_FAIXA          // número > 100 no LED
};

struct Comando {
  bool valido = false;
  Atuador alvo = Atuador::NENHUM;
  Acao acao = Acao::DESLIGAR;
  uint8_t valor = 0;  // só para Acao::DEFINIR (brilho 0..100)
  ErroComando erro = ErroComando::NENHUM;
};

constexpr size_t PAYLOAD_MAX = 16;  // bytes após remover espaços das pontas

Comando roteia(const char* topico, const uint8_t* payload, size_t len);

// Nome usado no tópico (led/buzzer/rele) ou nullptr para NENHUM.
const char* nomeAtuador(Atuador a);
const char* descricaoErro(ErroComando e);
