// Защита от повторного подключения заголовка
#pragma once

#include <random>

// Возвращает случайное целое число в диапазоне [min, max] (обе границы включены)
// inline защищает от ошибки multiple definition при подключении в несколько .cpp
inline int RandInt(int min, int max) {
  // Генератор создаётся один раз (static) и инициализируется случайным зерном от ОС
  static std::mt19937 gen(std::random_device{}());
  // Равномерное распределение чисел от min до max включительно
  return std::uniform_int_distribution<int>(min, max)(gen);
}
