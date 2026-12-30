#pragma once
#include <SDL3/SDL.h>

class Timer {
  Uint64 start_ticks = 0;

public:
  Timer() { restart(); }

  // Запустить или перезапустить таймер с нуля
  void restart() { start_ticks = SDL_GetTicksNS(); }

  // Сколько секунд прошло с момента старта/перезапуска
  float elapsed() const { return (SDL_GetTicksNS() - start_ticks) / 1e9f; }

  // Удобно для deltaTime: возвращает прошедшие секунды и сразу сбрасывает
  // таймер
  float tick() {
    Uint64 now = SDL_GetTicksNS();
    float dt = (now - start_ticks) / 1e9f;
    start_ticks = now;
    return dt;
  }
};
