// Защита от повторного подключения заголовка
#pragma once
#include "Btiles.hpp"
#include "SDL3/SDL.h"
#include "itemtable.hpp"
#include "map.hpp"
#include "tile.hpp"
#include "tools/pngloader.hpp"
#include <iterator>

// Числовые ID всех типов тайлов (индексы совпадают с позициями в массиве tiles
// ниже) T_NULL = 0 (трава/пустой тайл), T_LOG = 1 (бревно)
enum tileid { T_NULL, T_LOG };

// Обработчик разрушения бревна: заменяет тайл в клетке (x, y) на T_NULL (траву)
inline void breaklog(int x, int y, Map &mp) { mp.set(x, y, T_NULL); };
std::vector<std::string> tilefiles = {"", "assets/textures/tree.png"};

// Таблица (справочник) всех тайлов игры:
// порядок полей: { hardness, solid, dropitem, texture, oninteract }
inline Tile tiles[] = {
    {0, false, I_NULL, nullptr, nullptr}, // T_NULL: трава
    {5, true, I_LOG, nullptr, breaklog}}; // T_LOG: бревно (5 ударов)

// Возвращает количество типов тайлов в массиве tiles (std::size из <iterator>)

void setTileTextures(SDL_Renderer *r) {
  loadBTileTextures(r);
  for (int i = 0; i < tilefiles.size(); i++) {
    if (!tilefiles[i].empty())
      tiles[i].texture = LoadPNGToTexture(tilefiles[i], r);
  }
}
void clearTileTextures() {
  for (int i = 0; i < tilefiles.size(); i++) {
    SDL_DestroyTexture(tiles[i].texture);
  }
}
inline int getTilesSize() { return std::size(tiles); };
