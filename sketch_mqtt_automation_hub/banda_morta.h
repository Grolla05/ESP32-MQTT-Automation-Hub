#pragma once
// Publicador com banda morta em C++ puro (sem Arduino.h): testável no host.
// Só libera publish quando a leitura anda pelo menos `banda` desde o último valor
// ENVIADO (não o último lido: deriva lenta também acaba publicando), respeitando
// um intervalo mínimo entre envios e um heartbeat opcional (reenvia mesmo parado).
#include <stdint.h>

class PublicadorBandaMorta {
 public:
  // banda: variação mínima (mesma unidade da leitura) · intervaloMinMs: anti-rajada
  // heartbeatMs: 0 desliga; senão reenvia o valor atual a cada heartbeatMs.
  PublicadorBandaMorta(int32_t banda, uint32_t intervaloMinMs, uint32_t heartbeatMs = 0);

  bool devePublicar(int32_t valor, uint32_t agora) const;
  void marcaPublicado(int32_t valor, uint32_t agora);  // chamar só se o publish deu certo
  void reinicia() { temValor_ = false; }               // ex.: após reconectar ao broker

  bool temValor() const { return temValor_; }
  int32_t ultimoValor() const { return ultimo_; }

 private:
  int32_t banda_;
  uint32_t intervaloMin_;
  uint32_t heartbeat_;
  bool temValor_ = false;
  int32_t ultimo_ = 0;
  uint32_t enviadoEm_ = 0;
};
