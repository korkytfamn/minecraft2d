// Защита от повторного подключения заголовка
#pragma once

#include <vector>

using namespace std;

// Размер одного тайла в пикселях (совпадает с размером grass.png, log.png и
// player.png — 32x32)
inline constexpr int TILE_SIZE = 32;

// Структура игровой карты (двумерная сетка из ID тайлов)
struct Map {
  // Ширина карты в тайлах (количество столбцов)
  int sizeX = 32;
  // Высота карты в тайлах (количество строк)
  int sizeY = 32;

  // Двумерный массив тайлов: tiles[y][x] хранит числовой ID из enum tileid
  // (tiletanle.hpp)
  vector<vector<int>> tiles = vector<vector<int>>(sizeY, vector<int>(sizeX));

  // Безопасно ставит тайл с ID id в клетку (x, y) — игнорирует выход за границы
  // карты
  void set(int x, int y, int id) {
    if (x >= 0 && x < sizeX && y >= 0 && y < sizeY)
      tiles[y][x] = id;
  };

  // Безопасно возвращает ID тайла в клетке (x, y); при выходе за границы
  // возвращает 0 (T_NULL)
  int getTileType(int x, int y) {
    if (x >= 0 && x < sizeX && y >= 0 && y < sizeY)
      return tiles[y][x];
    return 0;
  };
};
