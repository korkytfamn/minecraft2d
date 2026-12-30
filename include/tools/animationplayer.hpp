#pragma

struct Animation {
  float cooldown = 0.2f;
  int frames = 4;
  vector<SDL_Texture *> frames;
  void returnToFirstFrame() {

  };

  void addFrame(SDL_Texture *tex) frames.push_back(tex);

  void runAnimation() {}
};
