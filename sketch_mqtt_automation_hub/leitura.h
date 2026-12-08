#pragma once
// Condicionamento das leituras analógicas em C++ puro: testável no host.
#include <stdint.h>

// Converte milivolts (analogReadMilliVolts) em 0..100 % dentro da faixa [mvMin, mvMax].
// Fora da faixa satura; faixa invertida (mvMin > mvMax) inverte o sentido.
uint8_t percentualDeMilivolts(uint32_t mv, uint32_t mvMin, uint32_t mvMax);

// Média móvel exponencial inteira: y += (x - y) / 2^shift. shift=3 ≈ média de 8 leituras.
class FiltroEMA {
 public:
  explicit FiltroEMA(uint8_t shift = 3) : shift_(shift) {}
  int32_t atualiza(int32_t amostra);
  int32_t valor() const { return (int32_t)(acc_ >> shift_); }
  bool iniciado() const { return iniciado_; }

 private:
  uint8_t shift_;
  int64_t acc_ = 0;  // valor << shift (preserva a fração)
  bool iniciado_ = false;
};
