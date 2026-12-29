#pragma once
#include "SDL3/SDL.h"
#include "locations.hpp"
#include "tools/pngloader.hpp" // pngloader!!
#include <SDL3/SDL_render.h>
#include <string>
#include <vector>
enum BTiletypes { T_GRASS };

struct BTile {
  BTiletypes type;
  SDL_Texture *texture;
};

std::vector<std::string> files = {"assets/textures/grass.png"};

BTile btiletable[] = {{T_GRASS, nullptr}};

void loadBTileTextures(SDL_Renderer *r) {
  for (int i = 0; i < files.size(); i++) {
    btiletable[i].texture = LoadPNGToTexture(files[i], r);
  }
}

void generate_background(location &loc, bool isgrass) {
  for (int i = 0; i < loc.background.tiles.size(); i++) {
    for (int j = 0; j < loc.background.tiles[i].size(); j++) {
      loc.background.set(j, i, T_GRASS); // temporary
    }
  }
}
void cleartextures() {
  for (int i = 0; i < files.size(); i++) {
    SDL_DestroyTexture(btiletable[i].texture);
  }
}
void DrawBackGround(location &loc, SDL_Renderer *r) {
  for (int i = 0; i < loc.background.tiles.size(); i++) {
    for (int j = 0; j < loc.background.tiles[i].size(); j++) {
      int type = loc.background.getTileType(j, i);
      SDL_FRect dst = {(float)(j * TILE_SIZE), (float)(i * TILE_SIZE),
                       (float)TILE_SIZE, (float)TILE_SIZE};
      SDL_RenderTexture(r, btiletable[type].texture, nullptr, &dst);
    }
  }
}
