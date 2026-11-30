#pragma once
#include <algorithm>
#include <cctype>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <map>
#include <string>
using std::max;
using std::min;
#define PROGMEM
#define HIGH 1
#define LOW 0
#define OUTPUT 1
extern uint32_t sim_millis;
extern std::map<int, int> sim_pwm;
extern std::map<int, int> sim_dig;
inline uint32_t millis() { return sim_millis; }
void sim_tick();
inline void delay(uint32_t ms) { for (uint32_t i = 0; i < ms; i++) sim_tick(); }
inline void pinMode(int, int) {}
inline void digitalWrite(int p, int v) { sim_dig[p] = v; }
inline void analogWrite(uint8_t p, int v) { sim_pwm[p] = v; }
inline long map(long x, long a, long b, long c, long d) { return (x - a) * (d - c) / (b - a) + c; }
#define constrain(amt, low, high) ((amt) < (low) ? (low) : ((amt) > (high) ? (high) : (amt)))
struct String {
  std::string s;
  String(const char *c = "") : s(c) {}
  long toInt() const { return atol(s.c_str()); }
  const char *c_str() const { return s.c_str(); }
};
struct SimSerial {
  std::deque<char> in;
  std::string out;
  void begin(int) {}
  int available() { return (int)in.size(); }
  char read() { char c = in.front(); in.pop_front(); return c; }
  void println(const char *s) { out += s; out += "\n"; }
  void printf(const char *fmt, ...) { char b[256]; va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a); out += b; }
  void feed(const char *s) { while (*s) in.push_back(*s++); }
};
extern SimSerial Serial;
