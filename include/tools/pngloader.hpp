// Защита от повторного подключения заголовка
#pragma once
#include <string>

// Опережающие объявления типов SDL3, чтобы не подключать весь SDL.h в заголовок
struct SDL_Texture;
struct SDL_Renderer;

// Загружает PNG-файл по пути dir и создаёт из него текстуру для рендерера r
// const std::string& позволяет передавать как переменную string, так и строковый литерал "file.png"
SDL_Texture *LoadPNGToTexture(const std::string &dir, SDL_Renderer *r);
