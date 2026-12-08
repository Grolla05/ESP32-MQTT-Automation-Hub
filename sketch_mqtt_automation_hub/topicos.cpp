#include "topicos.h"

#include <stdio.h>
#include <string.h>

namespace topicos {

bool segmentoValido(const char* s) {
  if (s == nullptr || *s == '\0') return false;
  for (; *s; ++s) {
    if (*s == '/' || *s == '+' || *s == '#') return false;
  }
  return true;
}

static bool grava(char* buf, size_t n, int escrito) {
  if (escrito < 0 || (size_t)escrito >= n) {
    if (n > 0) buf[0] = '\0';
    return false;
  }
  return true;
}

static bool invalido(char* buf, size_t n) {
  if (buf != nullptr && n > 0) buf[0] = '\0';
  return false;
}

bool sensor(char* buf, size_t n, const char* nome) {
  if (buf == nullptr || n == 0 || !segmentoValido(nome)) return invalido(buf, n);
  return grava(buf, n, snprintf(buf, n, "%s/sensor/%s", BASE, nome));
}

bool comando(char* buf, size_t n, const char* nome) {
  if (buf == nullptr || n == 0 || !segmentoValido(nome)) return invalido(buf, n);
  return grava(buf, n, snprintf(buf, n, "%s/cmd/%s", BASE, nome));
}

bool estado(char* buf, size_t n, const char* nome) {
  if (buf == nullptr || n == 0 || !segmentoValido(nome)) return invalido(buf, n);
  return grava(buf, n, snprintf(buf, n, "%s/%s/state", BASE, nome));
}

bool status(char* buf, size_t n) {
  if (buf == nullptr || n == 0) return invalido(buf, n);
  return grava(buf, n, snprintf(buf, n, "%s/status", BASE));
}

bool filtroComandos(char* buf, size_t n) {
  if (buf == nullptr || n == 0) return invalido(buf, n);
  return grava(buf, n, snprintf(buf, n, "%s/cmd/+", BASE));
}

}  // namespace topicos
