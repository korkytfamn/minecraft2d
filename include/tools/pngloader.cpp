#include "pngloader.hpp"
#include "SDL3/SDL.h"

// Загружает PNG-картинку с диска и превращает её в SDL_Texture (хранится в видеопамяти)
SDL_Texture *LoadPNGToTexture(const std::string &dir, SDL_Renderer *r) {
  // Загружаем изображение в оперативную память как поверхность (SDL_Surface)
  SDL_Surface *surf = SDL_LoadPNG(dir.c_str());
  // Если файл не найден или повреждён — возвращаем nullptr
  if (!surf)
    return nullptr;
  // Копируем поверхность в текстуру рендерера для быстрой отрисовки
  SDL_Texture *tex = SDL_CreateTextureFromSurface(r, surf);
  // Временная поверхность больше не нужна — освобождаем память
  SDL_DestroySurface(surf);
  return tex;
}
