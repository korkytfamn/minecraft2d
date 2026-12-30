// Подключаем модули игры: ввод, игрока, загрузчик PNG и мир
#include "input.hpp"
#include "player.hpp"
#include "tools/pngloader.hpp"
#include "world.hpp"
// Основные заголовки SDL3 (SDL_main.h нужен для кроссплатформенной точки входа)
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char *argv[]) {
  // Инициализируем видеоподсистему SDL (окно, рендер, события)
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("Ошибка SDL_Init: %s", SDL_GetError());
    return 1;
  }

  // Указатели на окно и рендерер (художник, который рисует в окне)
  SDL_Window *window = nullptr;
  SDL_Renderer *renderer = nullptr;

  // Создаём окно 800x600 и рендерер; флаг SDL_WINDOW_RESIZABLE позволяет
  // растягивать окно мышкой
  if (!SDL_CreateWindowAndRenderer("SDL3 Window", 800, 600,
                                   SDL_WINDOW_RESIZABLE, &window, &renderer)) {
    SDL_Log("Ошибка создания окна: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  // Создаём начальную локацию и случайно заполняем карту тайлами
  CreateWorld(true);
  // Освобождаем клетки под точкой спавна игрока, чтобы не застрять в дереве
  if (!locations.empty()) {
    Map &startWorld = getMap();
    int minTx = (int)std::floor((player.x + 8.0f) / TILE_SIZE);
    int maxTx = (int)std::floor((player.x + 23.999f) / TILE_SIZE);
    int minTy = (int)std::floor((player.y + 20.0f) / TILE_SIZE);
    int maxTy = (int)std::floor((player.y + 29.999f) / TILE_SIZE);
    for (int ty = minTy; ty <= maxTy; ty++) {
      for (int tx = minTx; tx <= maxTx; tx++) {
        startWorld.set(tx, ty, T_NULL);
      }
    }
  }
  SetTextures(renderer);
  SetPlayer(renderer);
  SetInventoryUI(renderer);
  // Флаг работы главного игрового цикла
  bool running = true;
  // Структура, куда SDL записывает каждое новое событие (клавиша, мышь,
  // закрытие окна)
  SDL_Event event;
  // Время предыдущего кадра в миллисекундах (нужно для расчёта dt)
  Uint64 lastTime = SDL_GetTicks();

  // Главный игровой цикл (выполняется каждый кадр)
  while (running) {
    // Вычисляем dt (delta time) — сколько секунд прошло с прошлого кадра,
    // чтобы скорость движения игрока не зависела от FPS
    Uint64 now = SDL_GetTicks();
    float dt = (now - lastTime) / 1000.0f;
    lastTime = now;

    // Разбираем все накопившиеся события SDL
    while (SDL_PollEvent(&event)) {
      // Закрытие окна (крестик)
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }
      // Выход по нажатию клавиши Escape
      if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
        running = false;
      }
      // Передаём событие в input.cpp: обновляет движение (WASD) и клик атаки
      // (ЛКМ)
      UpdateInput(event);
    }

    // Обновляем игрока (движение, коллизии, удары) и UI инвентаря
    UpdatePlayer(dt);
    UpdateInventoryUI(renderer, dt);

    // Заливаем экран тёмно-серым фоном перед отрисовкой нового кадра
    SDL_SetRenderDrawColor(renderer, 30, 30, 35, 255);
    SDL_RenderClear(renderer);

    // Рисуем все тайлы текущей локации, игрока, прогресс удара и инвентарь
    DrawMainWorld(renderer);
    Draw(renderer);
    DrawHitProgress(renderer);
    DrawInventoryUI(renderer);

    // Показываем готовый кадр на экране
    SDL_RenderPresent(renderer);
  }

  // Освобождаем память, занятую текстурами тайлов, фона, игрока и инвентаря
  clearDataBase();
  ClearPlayer();
  ClearInventoryUI();
  // Корректно закрываем рендерер, окно и саму библиотеку SDL
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}
