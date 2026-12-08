#include "roteador.h"

#include <ctype.h>
#include <string.h>

#include "topicos.h"

const char* nomeAtuador(Atuador a) {
  switch (a) {
    case Atuador::LED: return "led";
    case Atuador::BUZZER: return "buzzer";
    case Atuador::RELE: return "rele";
    default: return nullptr;
  }
}

const char* descricaoErro(ErroComando e) {
  switch (e) {
    case ErroComando::NENHUM: return "ok";
    case ErroComando::TOPICO_FORA: return "topico fora de cmd/";
    case ErroComando::ATUADOR_DESCONHECIDO: return "atuador desconhecido";
    case ErroComando::PAYLOAD_VAZIO: return "payload vazio";
    case ErroComando::PAYLOAD_LONGO: return "payload longo demais";
    case ErroComando::PAYLOAD_INVALIDO: return "payload invalido";
    case ErroComando::FORA_DA_FAIXA: return "valor fora da faixa";
  }
  return "?";
}

static Comando falha(ErroComando e, Atuador alvo = Atuador::NENHUM) {
  Comando c;
  c.valido = false;
  c.alvo = alvo;
  c.erro = e;
  return c;
}

static Comando ok(Atuador alvo, Acao acao, uint8_t valor = 0) {
  Comando c;
  c.valido = true;
  c.alvo = alvo;
  c.acao = acao;
  c.valor = valor;
  return c;
}

// Extrai o nome do atuador de "casa/esp32/cmd/<nome>". Retorna nullptr se o tópico
// tiver outro prefixo ou mais níveis (ex.: casa/esp32/cmd/led/state).
static const char* nomeDoTopico(const char* topico) {
  if (topico == nullptr) return nullptr;
  const size_t lb = strlen(topicos::BASE);
  if (strncmp(topico, topicos::BASE, lb) != 0) return nullptr;
  const char* resto = topico + lb;
  static const char kCmd[] = "/cmd/";
  if (strncmp(resto, kCmd, sizeof(kCmd) - 1) != 0) return nullptr;
  const char* nome = resto + sizeof(kCmd) - 1;
  if (!topicos::segmentoValido(nome)) return nullptr;
  return nome;
}

static bool igual(const char* a, const char* b) {
  for (; *a && *b; ++a, ++b) {
    if (toupper((unsigned char)*a) != toupper((unsigned char)*b)) return false;
  }
  return *a == '\0' && *b == '\0';
}

// Converte "0".."999" (só dígitos). Retorna -1 se inválido.
static int numero(const char* s) {
  if (*s == '\0') return -1;
  int v = 0;
  for (; *s; ++s) {
    if (!isdigit((unsigned char)*s)) return -1;
    v = v * 10 + (*s - '0');
    if (v > 999) return 1000;  // evita overflow; vira FORA_DA_FAIXA
  }
  return v;
}

Comando roteia(const char* topico, const uint8_t* payload, size_t len) {
  const char* nome = nomeDoTopico(topico);
  if (nome == nullptr) return falha(ErroComando::TOPICO_FORA);

  Atuador alvo = Atuador::NENHUM;
  if (strcmp(nome, "led") == 0) alvo = Atuador::LED;
  else if (strcmp(nome, "buzzer") == 0) alvo = Atuador::BUZZER;
  else if (strcmp(nome, "rele") == 0) alvo = Atuador::RELE;
  else return falha(ErroComando::ATUADOR_DESCONHECIDO);

  // Recorta espaços/\r\n das pontas sem copiar o buffer do PubSubClient.
  size_t ini = 0, fim = (payload == nullptr) ? 0 : len;
  while (ini < fim && isspace(payload[ini])) ++ini;
  while (fim > ini && isspace(payload[fim - 1])) --fim;
  const size_t tam = fim - ini;
  if (tam == 0) return falha(ErroComando::PAYLOAD_VAZIO, alvo);
  if (tam > PAYLOAD_MAX) return falha(ErroComando::PAYLOAD_LONGO, alvo);

  char txt[PAYLOAD_MAX + 1];
  for (size_t i = 0; i < tam; ++i) {
    const uint8_t ch = payload[ini + i];
    if (ch == 0 || ch > 0x7E) return falha(ErroComando::PAYLOAD_INVALIDO, alvo);
    txt[i] = (char)ch;
  }
  txt[tam] = '\0';

  if (igual(txt, "TOGGLE")) return ok(alvo, Acao::ALTERNAR);
  if (igual(txt, "ON")) return ok(alvo, Acao::LIGAR);
  if (igual(txt, "OFF")) return ok(alvo, Acao::DESLIGAR);

  if (alvo == Atuador::LED) {
    const int v = numero(txt);
    if (v < 0) return falha(ErroComando::PAYLOAD_INVALIDO, alvo);
    if (v > 100) return falha(ErroComando::FORA_DA_FAIXA, alvo);
    return ok(alvo, Acao::DEFINIR, (uint8_t)v);
  }

  if (strcmp(txt, "1") == 0) return ok(alvo, Acao::LIGAR);
  if (strcmp(txt, "0") == 0) return ok(alvo, Acao::DESLIGAR);
  if (alvo == Atuador::BUZZER && (igual(txt, "BEEP") || igual(txt, "BIP"))) {
    return ok(alvo, Acao::BIP);
  }
  return falha(ErroComando::PAYLOAD_INVALIDO, alvo);
}
