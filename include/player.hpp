// Защита от повторного подключения заголовка
#pragma once
#include "SDL3/SDL.h"
#include "input.hpp"
#include "inventory.hpp"
#include "itemtable.hpp"
#include "tiletanle.hpp"
#include "tools/pngloader.hpp"
#include "world.hpp"
#include <cmath>
#include <iostream>

// Данные игрока
struct Player {
  // Позиция игрока на экране в пикселях
  float x = 400.0f;
  float y = 300.0f;
  // Максимальное и текущее здоровье
  int max_hp = 100;
  int hp = 100;

  SDL_Texture *anim[16] = {};
  string path[16] = {"assets/textures/player/down_0.png",
                     "assets/textures/player/down_1.png",
                     "assets/textures/player/down_2.png",
                     "assets/textures/player/down_3.png",
                     "assets/textures/player/left_0.png",
                     "assets/textures/player/left_1.png",
                     "assets/textures/player/left_2.png",
                     "assets/textures/player/left_3.png",
                     "assets/textures/player/right_0.png",
                     "assets/textures/player/right_1.png",
                     "assets/textures/player/right_2.png",
                     "assets/textures/player/right_3.png",
                     "assets/textures/player/up_0.png",
                     "assets/textures/player/up_1.png",
                     "assets/textures/player/up_2.png",
                     "assets/textures/player/up_3.png"};
  int cur_texture_nap = 0;
  int prev_nap = 0;
  int cur = 0;
  float animTimer = 0.0f;
  float animSpeed = 0.12f;
  // Скорость движения в пикселях в секунду
  int speed = 100;
  // Накопленный прогресс ломания текущего тайла (сравнивается с hardness)
  int progress = 0;
  // Координаты и макс. прочность последнего ударенного тайла (без сохранения
  // HP на самих тайлах)
  int hitTileX = -1;
  int hitTileY = -1;
  int hitTileMax = 0;
  SDL_Texture *texture = nullptr;
};
// Глобальный объект игрока
inline Player player;
void SetPlayer(SDL_Renderer *r) {
  for (int i = 0; i < 16; i++) {
    player.anim[i] = LoadPNGToTexture(player.path[i], r);
  }
  player.texture = player.anim[0];
}
inline void ClearPlayer() {
  for (int i = 0; i < 16; i++) {
    if (player.anim[i]) {
      SDL_DestroyTexture(player.anim[i]);
      player.anim[i] = nullptr;
    }
  }
  player.texture = nullptr;
}
inline bool canStandAt(float px, float py, Map &world) {
  constexpr float boxX = 8.0f;
  constexpr float boxY = 20.0f;
  constexpr float boxW = 16.0f;
  constexpr float boxH = 10.0f;

  float left = px + boxX;
  float right = left + boxW - 0.001f;
  float top = py + boxY;
  float bottom = top + boxH - 0.001f;

  int minTx = (int)std::floor(left / TILE_SIZE);
  int maxTx = (int)std::floor(right / TILE_SIZE);
  int minTy = (int)std::floor(top / TILE_SIZE);
  int maxTy = (int)std::floor(bottom / TILE_SIZE);

  for (int ty = minTy; ty <= maxTy; ty++) {
    for (int tx = minTx; tx <= maxTx; tx++) {
      if (tx < 0 || tx >= world.sizeX || ty < 0 || ty >= world.sizeY)
        return false;
      if (world.getTileType(tx, ty) != T_NULL)
        return false;
    }
  }
  return true;
}
// Обновление логики игрока каждый кадр (перегрузка Update по float dt, отдельно
// от Update(SDL_Event&))
inline void UpdatePlayer(float dt) {
  // Двигаем игрока с учётом коллизий (раздельно по осям X и Y, чтобы
  // скользить вдоль тайлов): проходить можно только через T_NULL
  float nextX = player.x + input.moveX * player.speed * dt;
  float nextY = player.y + input.moveY * player.speed * dt;
  if (!locations.empty()) {
    Map &world = getMap();
    if (canStandAt(nextX, player.y, world))
      player.x = nextX;
    if (canStandAt(player.x, nextY, world))
      player.y = nextY;
  } else {
    player.x = nextX;
    player.y = nextY;
  }
  bool moving = (input.moveX != 0.0f || input.moveY != 0.0f);
  if (moving) {
    if (input.moveX == -1.0f)
      player.cur_texture_nap = 4;
    else if (input.moveX == 1.0f)
      player.cur_texture_nap = 8;
    else if (input.moveY == -1.0f)
      player.cur_texture_nap = 12;
    else if (input.moveY == 1.0f)
      player.cur_texture_nap = 0;

    if (player.prev_nap != player.cur_texture_nap) {
      player.cur = 0;
      player.animTimer = 0.0f;
      player.prev_nap = player.cur_texture_nap;
    } else {
      player.animTimer += dt;
      if (player.animTimer >= player.animSpeed) {
        player.animTimer -= player.animSpeed;
        player.cur = (player.cur + 1) % 4;
      }
    }
  } else {
    player.cur = 0;
    player.animTimer = 0.0f;
  }
  player.texture = player.anim[player.cur_texture_nap + player.cur];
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
        // Если ударили другой тайл — старый прогресс сбрасывается (без
        // сохранения HP на каждом тайле)
        if (tx != player.hitTileX || ty != player.hitTileY) {
          player.progress = 0;
          player.hitTileX = tx;
          player.hitTileY = ty;
          player.hitTileMax = tiles[tile].hardness;
        }
        // Увеличиваем прогресс разрушения на 1 удар за клик
        player.progress += 1;
        // Если накоплено достаточно ударов (достигнута прочность тайла)
        if (player.progress >= tiles[tile].hardness) {
          // Если у тайла задана функция взаимодействия (oninteract) — вызываем
          // её
          if (tiles[tile].oninteract != nullptr) {
            player.progress = 0;
            player.hitTileX = -1;
            player.hitTileY = -1;
            player.hitTileMax = 0;
            // Например, для T_LOG вызовется breaklog(), который заменит тайл на
            // T_NULL
            tiles[tile].oninteract(tx, ty, world);
            inventory.add_item(tiles[tile].dropitem, 1);
            // tiles[tile].type = I_NULL;
            // add item to player's inventory soon
            inventory.cout_inv();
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
  if (!player.texture)
    return;
  SDL_FRect dst = {player.x, player.y, 32, 32};
  SDL_RenderTexture(r, player.texture, nullptr, &dst);
}
inline void DrawHitProgress(SDL_Renderer *r) {
  if (player.progress <= 0 || player.hitTileX < 0 || player.hitTileY < 0 ||
      locations.empty())
    return;
  Map &world = getMap();
  int tile = world.getTileType(player.hitTileX, player.hitTileY);
  if (tile < 0 || tile >= getTilesSize() || tiles[tile].dropitem == I_NULL)
    return;

  float texW = (float)TILE_SIZE;
  float texH = (float)TILE_SIZE;
  if (tiles[tile].texture)
    SDL_GetTextureSize(tiles[tile].texture, &texW, &texH);

  std::string label =
      std::to_string(player.progress) + "/" + std::to_string(player.hitTileMax);
  const float charSize = (float)SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;
  float textW = (float)label.size() * charSize;
  float textX =
      (float)(player.hitTileX * TILE_SIZE) + ((float)TILE_SIZE - textW) * 0.5f;
  float tileTopY = (float)((player.hitTileY + 1) * TILE_SIZE) - texH;
  float textY = tileTopY - charSize - 4.0f;
  if (textY < 2.0f)
    textY = 2.0f;

  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
  SDL_FRect bg = {textX - 3.0f, textY - 2.0f, textW + 6.0f, charSize + 4.0f};
  SDL_SetRenderDrawColor(r, 20, 18, 28, 200);
  SDL_RenderFillRect(r, &bg);
  SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
  SDL_RenderDebugText(r, textX, textY, label.c_str());
}
