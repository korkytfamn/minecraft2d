// Защита от повторного подключения заголовка
#pragma once

// Карта, таблица всех видов тайлов и генератор случайных чисел
#include "map.hpp"
#include "tiletanle.hpp"
#include "tools/rand.hpp"

// Заполняет переданную карту случайными ID тайлов (inline — чтобы не было ошибок линковки)
inline void genWorld(Map &world) {
  // Общее количество зарегистрированных типов тайлов (сейчас 2: T_NULL=0 и T_LOG=1)
  int mx = getTilesSize();
  // Проходим по всем строкам (i -> Y) и столбцам (j -> X) сетки
  for (int i = 0; i < (int)world.tiles.size(); i++) {
    for (int j = 0; j < (int)world.tiles[i].size(); j++) {
      // RandInt включает обе границы, поэтому передаём mx - 1 (от 0 до 1 включительно)
      world.set(j, i, RandInt(0, mx - 1));
    }
  }
}
