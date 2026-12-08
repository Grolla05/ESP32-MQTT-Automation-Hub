#include "anti_eco.h"

#include <string.h>

bool EstadoPublicado::devePublicar(const char* payload) const {
  if (payload == nullptr) return false;
  if (!conhecido_) return true;
  return strncmp(ultimo_, payload, TAM) != 0;
}

void EstadoPublicado::marcaPublicado(const char* payload) {
  if (payload == nullptr) return;
  strncpy(ultimo_, payload, TAM - 1);
  ultimo_[TAM - 1] = '\0';
  conhecido_ = true;
}
