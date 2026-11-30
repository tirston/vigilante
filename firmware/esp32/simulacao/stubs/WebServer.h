#pragma once
#include "Arduino.h"
struct WebServer {
  std::map<std::string, std::function<void()>> rotas;
  std::map<std::string, std::string> args;
  std::string resposta;
  WebServer(int) {}
  void on(const char *p, std::function<void()> f) { rotas[p] = f; }
  void begin() {}
  void handleClient() {}
  String arg(const char *n) { return String(args[n].c_str()); }
  void send(int, const char *, const char *b) { resposta = b; }
  void send_P(int, const char *, const char *b) { resposta = b; }
  void req(const char *rota, std::map<std::string, std::string> a) { args = a; rotas[rota](); }
};
