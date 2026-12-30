// Защита от повторного подключения заголовка
#pragma once
#include <SDL3/SDL.h>
#include <string>
// Числовые ID всех предметов в игре (I_NULL — отсутствие предмета, I_LOG —
// бревно)
enum Items { I_NULL, I_LOG };

struct Item {
  SDL_Texture *texture;
  std::string name;
  Items type;
  int max_count;
  int hardness = -1;
  bool (*onUse)();
};

inline Item itemdata[] = {
    {nullptr, "nil", I_NULL, 0, -1, nullptr}, // onuse = attack;
    {nullptr, "Log", I_LOG, 64, -1, nullptr}};
