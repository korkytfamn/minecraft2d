// Подключаем объявление структуры Input и глобального объекта input
#include "input.hpp"
#include <SDL3/SDL.h>

// Обновляет состояние ввода по пришедшему событию SDL и текущему состоянию
// клавиш
void UpdateInput(SDL_Event &e) {
  // Переключение инвентаря по клавише I (без автоповтора при удержании)
  if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_I && !e.key.repeat) {
    input.OpenINV = !input.OpenINV;
    input.canAttack = !input.OpenINV;
    input.attacked = false;
    input.invClicked = false;
    if (input.OpenINV) {
      input.moveX = 0.0f;
      input.moveY = 0.0f;
    }
    return;
  }

  // Если инвентарь открыт — он полностью перехватывает управление
  if (input.OpenINV) {
    input.moveX = 0.0f;
    input.moveY = 0.0f;
    input.canAttack = false;
    input.attacked = false;
    if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
        e.button.button == SDL_BUTTON_LEFT) {
      input.invClickX = e.button.x;
      input.invClickY = e.button.y;
      input.invClicked = true;
    }
    return;
  }

  // Сначала сбрасываем вектор движения, чтобы пересчитать его заново
  input.moveY = 0.f;
  input.moveX = 0.f;

  // Получаем массив состояний всех клавиш (true — нажата, false — отпущена)
  const bool *keys = SDL_GetKeyboardState(nullptr);

  // Ось Y в SDL направлена вниз: W уменьшает Y (вверх), S увеличивает Y (вниз)
  if (keys[SDL_SCANCODE_W])
    input.moveY = -1.0f;
  if (keys[SDL_SCANCODE_S])
    input.moveY = 1.0f;
  // Ось X направлена вправо: A уменьшает X (влево), D увеличивает X (вправо)
  if (keys[SDL_SCANCODE_A])
    input.moveX = -1.0f;
  if (keys[SDL_SCANCODE_D])
    input.moveX = 1.0f;

  // Если нажали кнопку мыши и атака разрешена
  if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && input.canAttack) {
    // Проверяем, что нажата именно левая кнопка мыши (ЛКМ)
    if (e.button.button == SDL_BUTTON_LEFT) {
      // Запоминаем координаты клика (в пикселях окна) и ставим флаг для
      // player.hpp
      input.attackX = e.button.x;
      input.attackY = e.button.y;
      input.attacked = true;
    }
  }
}
