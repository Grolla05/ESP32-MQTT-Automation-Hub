#include "atuadores.h"

#include <stdio.h>

Atuadores::Atuadores(uint32_t duracaoBipMs) : duracaoBip_(duracaoBipMs) {}

uint8_t Atuadores::aplicaLed(const Comando& c) {
  uint8_t novo = led_;
  switch (c.acao) {
    case Acao::DEFINIR: novo = c.valor > 100 ? 100 : c.valor; break;
    case Acao::LIGAR: novo = ultimoBrilho_; break;
    case Acao::DESLIGAR: novo = 0; break;
    case Acao::ALTERNAR: novo = led_ ? 0 : ultimoBrilho_; break;
    case Acao::BIP: return 0;  // não se aplica ao LED
  }
  if (novo > 0) ultimoBrilho_ = novo;
  if (novo == led_) return 0;
  led_ = novo;
  return MUDOU_LED;
}

uint8_t Atuadores::aplicaLiga(bool& alvo, Acao acao, uint8_t bit) {
  bool novo = alvo;
  switch (acao) {
    case Acao::LIGAR: novo = true; break;
    case Acao::DESLIGAR: novo = false; break;
    case Acao::ALTERNAR: novo = !alvo; break;
    default: return 0;
  }
  if (novo == alvo) return 0;
  alvo = novo;
  return bit;
}

uint8_t Atuadores::aplica(const Comando& c, uint32_t agora) {
  if (!c.valido) return 0;
  switch (c.alvo) {
    case Atuador::LED: return aplicaLed(c);
    case Atuador::RELE: return aplicaLiga(rele_, c.acao, MUDOU_RELE);
    case Atuador::BUZZER:
      if (c.acao == Acao::BIP) {
        bipAtivo_ = true;
        bipDesde_ = agora;
        if (buzzer_) return 0;
        buzzer_ = true;
        return MUDOU_BUZZER;
      }
      bipAtivo_ = false;  // ON/OFF/TOGGLE explícitos cancelam o BEEP em andamento
      return aplicaLiga(buzzer_, c.acao, MUDOU_BUZZER);
    case Atuador::NENHUM: break;
  }
  return 0;
}

uint8_t Atuadores::tick(uint32_t agora) {
  if (!bipAtivo_) return 0;
  if ((uint32_t)(agora - bipDesde_) < duracaoBip_) return 0;
  bipAtivo_ = false;
  if (!buzzer_) return 0;
  buzzer_ = false;
  return MUDOU_BUZZER;
}

bool Atuadores::formataEstado(Atuador a, char* buf, size_t n) const {
  if (buf == nullptr || n == 0) return false;
  int r = -1;
  switch (a) {
    case Atuador::LED: r = snprintf(buf, n, "%u", (unsigned)led_); break;
    case Atuador::BUZZER: r = snprintf(buf, n, "%s", buzzer_ ? "ON" : "OFF"); break;
    case Atuador::RELE: r = snprintf(buf, n, "%s", rele_ ? "ON" : "OFF"); break;
    case Atuador::NENHUM: break;
  }
  if (r < 0 || (size_t)r >= n) {
    buf[0] = '\0';
    return false;
  }
  return true;
}

uint8_t dutyLed(uint8_t percentual) {
  if (percentual >= 100) return 255;
  const uint32_t p = percentual;
  return (uint8_t)((p * p * 255u + 5000u) / 10000u);
}
