#pragma once
// Anti-eco do lado do publish, em C++ puro: testável no host.
// Guarda o último payload publicado em um tópico de estado e só libera novo publish
// se o texto mudou. Depois de reconectar, invalida() força republicar tudo (retained
// pode ter sido limpo por alguém, e o dashboard precisa ver o estado real).
#include <stddef.h>

class EstadoPublicado {
 public:
  static constexpr size_t TAM = 24;

  bool devePublicar(const char* payload) const;
  void marcaPublicado(const char* payload);  // chamar só se o publish deu certo
  void invalida() { conhecido_ = false; }
  bool conhecido() const { return conhecido_; }

 private:
  char ultimo_[TAM] = {0};
  bool conhecido_ = false;
};
