#pragma once
// Montagem de tópicos MQTT em C++ puro (sem Arduino.h): testável no host.
//
// Árvore de tópicos (payload sempre texto cru, sem JSON):
//   casa/esp32/status            "online" / "offline"  (retained, LWT)
//   casa/esp32/sensor/<nome>     leitura do sensor     (ldr/pot retained, botões não)
//   casa/esp32/cmd/<atuador>     comando recebido      (o ESP32 assina casa/esp32/cmd/+)
//   casa/esp32/<atuador>/state   estado confirmado     (retained)
//
// O estado fica FORA de cmd/: a assinatura cmd/+ nunca recebe o próprio estado
// de volta (primeira barreira contra eco).
#include <stddef.h>

namespace topicos {

constexpr const char* BASE = "casa/esp32";
constexpr size_t TAM_MAX = 64;  // buffer recomendado para qualquer tópico do projeto

// Segmento válido: não vazio, sem '/', '+', '#' (curingas não entram em tópico de publish).
bool segmentoValido(const char* s);

// Todas retornam false (e buf vazio) se o segmento for inválido ou não couber em n bytes.
bool sensor(char* buf, size_t n, const char* nome);    // casa/esp32/sensor/<nome>
bool comando(char* buf, size_t n, const char* nome);   // casa/esp32/cmd/<nome>
bool estado(char* buf, size_t n, const char* nome);    // casa/esp32/<nome>/state
bool status(char* buf, size_t n);                      // casa/esp32/status
bool filtroComandos(char* buf, size_t n);              // casa/esp32/cmd/+

}  // namespace topicos
