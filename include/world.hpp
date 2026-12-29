// Защита от повторного подключения заголовка
#pragma once

// Генератор карты, структура локации, карта, таблица тайлов и загрузчик PNG
#include "Btiles.hpp"
#include "genWorld.hpp"
#include "locations.hpp"
#include "map.hpp"
#include "tiletanle.hpp"
#include "tools/pngloader.hpp"
// Список всех локаций в мире (inline защищает от ошибки multiple definition при
// линковке)
inline vector<location> locations;
// Индекс текущей активной локации в векторе locations
inline int curLocation = 0;

// Возвращает ссылку (&) на карту текущей локации, чтобы изменения сохранялись в
// мире, а не в копии
inline Map &getMap() { return locations[curLocation].map; };

// Создаёт текущую локацию (если её ещё нет в векторе) и генерирует в ней
// случайные тайлы
inline void CreateWorld(bool needgrass) {
  if (curLocation >= (int)locations.size())
    locations.resize(curLocation + 1);
  generate_background(locations[curLocation], needgrass);
  genWorld(locations[curLocation].map);
};

// Переключает активную локацию по её индексу с проверкой, что такой индекс
// существует
inline void switchLoc(int id) {
  if (id >= 0 && id < (int)locations.size())
    curLocation = id;
};

// Загружает PNG-текстуры для каждого типа тайла в глобальном массиве tiles
// (параметр mp пока оставлен на будущее, если у разных карт будут свои
// текстуры)
void SetTextures(SDL_Renderer *r) { setTileTextures(r); }
// Возвращает индекс текущей локации
inline int getCurLoc() { return curLocation; };
void clearDataBase() {
  cleartextures();
  clearTileTextures();
}
// Рисует все тайлы текущей локации на экране
inline void DrawMainWorld(SDL_Renderer *r) {
  // Защита от обращения за границы вектора locations
  if (curLocation < 0 || curLocation >= (int)locations.size())
    return;
  DrawBackGround(locations[curLocation], r);
  // i — номер строки (ось Y), j — номер столбца (ось X)
  for (int i = 0; i < (int)locations[curLocation].map.tiles.size(); i++) {
    for (int j = 0; j < (int)locations[curLocation].map.tiles[i].size(); j++) {
      // Получаем ID тайла в клетке [i][j]
      int tiletype = locations[curLocation].map.tiles[i][j];
      // Пропускаем неизвестные ID, чтобы не выйти за границы массива tiles
      if (tiletype < 0 || tiletype >= getTilesSize())
        continue;
      // Переводим индексы клетки в пиксели окна (j -> X, i -> Y) и задаём
      // размер TILE_SIZE x TILE_SIZE
      SDL_FRect dst = {(float)(j * TILE_SIZE), (float)(i * TILE_SIZE),
                       (float)TILE_SIZE, (float)TILE_SIZE};
      // Отрисовываем текстуру тайла в прямоугольник dst (nullptr — берём всю
      // текстуру целиком)
      if (tiles[tiletype].texture)
        SDL_RenderTexture(r, tiles[tiletype].texture, nullptr, &dst);
    }
  }
}
