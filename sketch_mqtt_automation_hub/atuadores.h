#pragma once
// Estado dos atuadores (LED PWM, buzzer, relé via transistor) em C++ puro: testável no host.
// Aplica Comandos já validados pelo roteador; o .ino só copia o estado para os pinos.
// Retorna máscara do que MUDOU: comando que não muda nada não gera publish (anti-eco).
#include <stddef.h>
#include <stdint.h>

#include "roteador.h"

class Atuadores {
 public:
  static constexpr uint8_t MUDOU_LED = 1;
  static constexpr uint8_t MUDOU_BUZZER = 2;
  static constexpr uint8_t MUDOU_RELE = 4;

  explicit Atuadores(uint32_t duracaoBipMs = 200);

  uint8_t aplica(const Comando& c, uint32_t agora);
  // Desliga o buzzer quando o BEEP vence. Chamar todo loop.
  uint8_t tick(uint32_t agora);

  uint8_t led() const { return led_; }  // brilho 0..100 %
  bool buzzer() const { return buzzer_; }
  bool rele() const { return rele_; }
  bool bipAtivo() const { return bipAtivo_; }

  // Payload do tópico .../state: LED "0".."100", buzzer/relé "ON"/"OFF".
  bool formataEstado(Atuador a, char* buf, size_t n) const;

 private:
  uint8_t aplicaLed(const Comando& c);
  uint8_t aplicaLiga(bool& alvo, Acao acao, uint8_t bit);

  uint32_t duracaoBip_;
  uint8_t led_ = 0;
  uint8_t ultimoBrilho_ = 100;  // brilho restaurado por "ON"
  bool buzzer_ = false;
  bool rele_ = false;
  bool bipAtivo_ = false;
  uint32_t bipDesde_ = 0;
};

// Brilho percebido -> duty de 8 bits (curva gama ~2: 50 % visual não fica "quase cheio").
uint8_t dutyLed(uint8_t percentual);
