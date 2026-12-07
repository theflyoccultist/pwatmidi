#include <cstdlib>
#include <string>
#include "AudioState.hpp"
#include "EventQueue.hpp"
#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"
#include "SDL3_ttf/SDL_ttf.h"

class UI {
  public:
    explicit UI(SpscQueue<256> &audioQueue, AudioState &state);
    UI(UI &&) = delete;
    UI(const UI &) = delete;
    UI &operator=(UI &&) = delete;
    UI &operator=(const UI &) = delete;

    void run();
    void setText(const std::string &s);
    void draw();

    ~UI();

  private:
    void rebuildTexture();

    SpscQueue<256> &audioQueue_;
    AudioState &state_;

    int texW = 0, texH = 0;
    std::string text = "welcome";
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *textTexture = nullptr;
    TTF_Font *font;
    SDL_Event e;
};
