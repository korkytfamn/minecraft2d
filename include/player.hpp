// Защита от повторного подключения заголовка
#pragma once
#include "SDL3/SDL.h"
#include "input.hpp"
#include "itemtable.hpp"
#include "tiletanle.hpp"
#include "tools/pngloader.hpp"
#include "world.hpp"
#include <iostream>

// Данные игрока
struct Player {
  // Позиция игрока на экране в пикселях
  float x = 400.0f;
  float y = 300.0f;
  // Максимальное и текущее здоровье
  int max_hp = 100;
  int hp = 100;
  // Скорость движения в пикселях в секунду
  int speed = 100;
  // Накопленный прогресс ломания текущего тайла (сравнивается с hardness)
  int progress = 0;
  SDL_Texture *texture = nullptr;
};
// Глобальный объект игрока
inline Player player;
void SetPlayer(SDL_Renderer *r) {
  player.texture = LoadPNGToTexture("assets/textures/player.png", r);
}
// Обновление логики игрока каждый кадр (перегрузка Update по float dt, отдельно
// от Update(SDL_Event&))
inline void UpdatePlayer(float dt) {
  // Двигаем игрока с учётом направления из input, скорости и времени кадра dt
  player.x += input.moveX * player.speed * dt;
  player.y += input.moveY * player.speed * dt;

  // Если мир ещё не создан (локаций нет), дальше работать с картой нельзя
  if (locations.empty())
    return;
  // Берём ссылку (&) на реальную карту текущей локации, чтобы изменения тайлов
  // сохранялись
  Map &world = getMap();

  // Если был зафиксирован клик атаки и координаты неотрицательные
  if (input.attacked && input.attackX >= 0.0f && input.attackY >= 0.0f) {
    // Переводим координаты клика из пикселей окна в индексы клетки карты
    int tx = (int)(input.attackX / TILE_SIZE);
    int ty = (int)(input.attackY / TILE_SIZE);
    // Проверяем, что клик попал внутрь сетки карты
    if (tx >= 0 && tx < world.sizeX && ty >= 0 && ty < world.sizeY) {
      // Узнаём ID тайла под курсором
      int tile = world.getTileType(tx, ty);
      // Проверяем, что из этого тайла вообще что-то выпадает (то есть его можно
      // ломать)
      if (tiles[tile].dropitem != I_NULL) {
        // Увеличиваем прогресс разрушения на 1 удар за клик
        player.progress += 1;
        // Если накоплено достаточно ударов (достигнута прочность тайла)
        if (player.progress >= tiles[tile].hardness) {
          // Если у тайла задана функция взаимодействия (oninteract) — вызываем
          // её
          if (tiles[tile].oninteract != nullptr) {
            player.progress = 0;
            // Например, для T_LOG вызовется breaklog(), который заменит тайл на
            // T_NULL
            tiles[tile].oninteract(tx, ty, world);
            // tiles[tile].type = I_NULL;
            // add item to player's inventory soon
            cout << "successfully collected a log!\n";
          }
        }
      }
    }
    // Сбрасываем состояние атаки, чтобы один клик не засчитывался каждый кадр
    // подряд
    input.attacked = false;
    input.attackX = -1.0f;
    input.attackY = -1.0f;
  }
};
void Draw(SDL_Renderer *r) {
  SDL_FRect dst = {player.x, player.y, 32, 32};
  SDL_RenderTexture(r, player.texture, nullptr, &dst);
}
