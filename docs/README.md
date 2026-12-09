# Documentação da Central MQTT de Automação

Bem-vindo à documentação da **Central MQTT de Automação**, o ESP32 que publica sensores e obedece comandos por MQTT. Ela foi escrita em **módulos**: cada arquivo trata de um assunto e pode ser lido sozinho, mas a ordem numérica conta a história do projeto do começo ao fim.

> **Fonte da verdade:** o código em `sketch_mqtt_automation_hub/` e os testes em `tests/`. Se algo aqui divergir do código, o código vale, e esta documentação deve ser corrigida.

---

## Por onde começar

**Tabela 1 — Trilhas de leitura**

| Quem é você | O que quer | Leia, nesta ordem |
| --- | --- | --- |
| Maker | Montar e ver funcionando | [01](01-visao-geral.md) → [02](02-guia-de-montagem.md) → [05](05-build-e-ambiente.md) → [07](07-solucao-de-problemas.md) |
| Estudante de eletrônica | Entender o circuito | [03](03-hardware-e-esquematico.md) |
| Quem quer aprender MQTT | Tópicos, retained, LWT, eco | [01](01-visao-geral.md) → [04](04-arquitetura.md) |
| Desenvolvedor | Alterar e testar o código | [04](04-arquitetura.md) → [05](05-build-e-ambiente.md) → [06](06-testes.md) → [09](09-contribuindo.md) |

---

## Mapa dos módulos

| # | Módulo | Do que trata |
| --- | --- | --- |
| 01 | [Visão geral](01-visao-geral.md) | Objetivo, fluxo pub/sub e a árvore de tópicos |
| 02 | [Guia de montagem](02-guia-de-montagem.md) | Peças, passo a passo na protoboard e tabela de ligações |
| 03 | [Hardware e esquemático](03-hardware-e-esquematico.md) | Cada bloco do circuito, cálculos e simulação no LTspice |
| 04 | [Arquitetura do firmware](04-arquitetura.md) | Módulos puros × `.ino`, anti-eco, banda morta, reconexão |
| 05 | [Build e ambiente](05-build-e-ambiente.md) | Arduino IDE, bibliotecas, `secrets.h`, broker Docker e Node-RED |
| 06 | [Testes](06-testes.md) | O que os 58 testes cobrem, como rodar e o CI |
| 07 | [Solução de problemas](07-solucao-de-problemas.md) | Sintoma → causa → solução |
| 09 | [Contribuindo](09-contribuindo.md) | Fluxo de branch/PR e checklist |
