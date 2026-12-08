#include "leitura.h"

uint8_t percentualDeMilivolts(uint32_t mv, uint32_t mvMin, uint32_t mvMax) {
  if (mvMin == mvMax) return mv >= mvMax ? 100 : 0;
  if (mvMin > mvMax) return (uint8_t)(100 - percentualDeMilivolts(mv, mvMax, mvMin));
  if (mv <= mvMin) return 0;
  if (mv >= mvMax) return 100;
  return (uint8_t)(((uint64_t)(mv - mvMin) * 100u + (mvMax - mvMin) / 2) / (mvMax - mvMin));
}

int32_t FiltroEMA::atualiza(int32_t amostra) {
  const int64_t x = (int64_t)amostra * ((int64_t)1 << shift_);
  if (!iniciado_) {
    acc_ = x;  // primeira amostra não parte do zero
    iniciado_ = true;
  } else {
    acc_ += (x - acc_) / ((int64_t)1 << shift_);
  }
  return valor();
}
