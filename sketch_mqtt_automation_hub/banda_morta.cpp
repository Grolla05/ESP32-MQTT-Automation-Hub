#include "banda_morta.h"

PublicadorBandaMorta::PublicadorBandaMorta(int32_t banda, uint32_t intervaloMinMs,
                                           uint32_t heartbeatMs)
    : banda_(banda < 0 ? -banda : banda), intervaloMin_(intervaloMinMs), heartbeat_(heartbeatMs) {}

bool PublicadorBandaMorta::devePublicar(int32_t valor, uint32_t agora) const {
  if (!temValor_) return true;
  const uint32_t passou = agora - enviadoEm_;
  if (passou < intervaloMin_) return false;
  const int64_t delta = (int64_t)valor - (int64_t)ultimo_;
  const int64_t absDelta = delta < 0 ? -delta : delta;
  if (absDelta > 0 && absDelta >= banda_) return true;
  if (heartbeat_ > 0 && passou >= heartbeat_) return true;
  return false;
}

void PublicadorBandaMorta::marcaPublicado(int32_t valor, uint32_t agora) {
  temValor_ = true;
  ultimo_ = valor;
  enviadoEm_ = agora;
}
