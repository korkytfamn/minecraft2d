// Защита от повторного подключения заголовка
#pragma once

#include "itemtable.hpp"
#include "tools/pngloader.hpp"
using namespace std;

// Опережающее объявление текстуры SDL3
struct SDL_Texture;

// Описание одного предмета (для будущего инвентаря)
struct Item {
  // Текстура (иконка) предмета для отрисовки в инвентаре или на земле
  SDL_Texture *texture;
  // Тип/ID предмета из enum Items (itemtable.hpp)
  Items type;
  // Указатель на функцию, которая сработает при использовании предмета (nullptr — нельзя использовать)
  bool (*onUse)();
};
