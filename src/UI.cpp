#include "UI.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <format>
#include <string>
#include <vector>
#include "Scale.hpp"

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;

UI::UI(SpscQueue<256> &audioQueue, AudioState &state) : audioQueue_(audioQueue), state_(state) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s\n", SDL_GetError());
        return;
    }

    if (!SDL_CreateWindowAndRenderer("pwatmidi", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE,
                                     &window, &renderer)) {
        SDL_Log("Couldn't create window and renderer: %s\n", SDL_GetError());
        return;
    }

    SDL_SetRenderLogicalPresentation(renderer, WINDOW_WIDTH, WINDOW_HEIGHT,
                                     SDL_LOGICAL_PRESENTATION_LETTERBOX);

    if (!TTF_Init()) {
        SDL_Log("SDL_ttf could not initialize: %s\n", SDL_GetError());
        return;
    }

    font = TTF_OpenFont("/usr/share/fonts/truetype/freefont/FreeSans.ttf", 18.0f);
    if (!font) {
        SDL_Log("Failed to load font: %s\n", SDL_GetError());
        return;
    }

    SDL_Color textColor = {255, 255, 255, SDL_ALPHA_OPAQUE};
    SDL_Surface *textSurface = TTF_RenderText_Blended(font, text.c_str(), 0, textColor);
    if (!textSurface) {
        SDL_Log("Failed to create text surface: %s\n", SDL_GetError());
        return;
    }
    textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    texW = textSurface->w;
    texH = textSurface->h;
    SDL_DestroySurface(textSurface);
}

void UI::run() {
    bool running = true;

    constexpr int BASE_OCTAVE = 4;
    int target_octave = 5;

    SCALE scale = SCALE::MAJOR;
    std::vector<int> current_scale = scl::scales.at(scale);
    size_t num_of_notes_in_octave = current_scale.size();

    size_t key = 0;
    bool muted = false;
    while (running) {
        SDL_PollEvent(&e);
        draw();

        if (e.type == SDL_EVENT_KEY_DOWN) {
            SDL_Keycode ch = e.key.key;
            switch (ch) {

            case SDLK_F3: {
                // Toggle mute
                muted = !muted;
                break;
            }

            case SDLK_F5: {
                // Switch -1 scale
                --scale;
                current_scale = scl::scales.at(scale);
                num_of_notes_in_octave = current_scale.size();
                break;
            }

            case SDLK_F6: {
                // Switch +1 scale
                ++scale;
                current_scale = scl::scales.at(scale);
                num_of_notes_in_octave = current_scale.size();
                break;
            }

            case SDLK_F7: {
                // Transpose -1 semitone
                std::ranges::for_each(current_scale, [](int &s) {
                    s--;
                    if (s == -1) {
                        s += 12;
                    }
                });
                break;
            }

            case SDLK_F8: {
                // Transpose +1 semitone
                std::ranges::for_each(current_scale, [](int &s) {
                    s++;
                    s = s % 12;
                });
                break;
            }

            case SDLK_ESCAPE:
                // Quit
                running = false;
                break;

            case SDLK_A ... SDLK_Z: {
                std::string buffer =
                    "=== PipeWire Controller ===\n"
                    "Volume:   [" +
                    std::format("{:.2f}", state_.vol.load()) +
                    "]\n"
                    "Frequency: [" +
                    std::format("{:.1f}", state_.freq.load()) +
                    "Hz]\n"
                    "Controls: Up/Down (Vol), Left/Right "
                    "(-/+ Octave), F3 (Mute), \n"
                    "F5/F6 (-/+ Switch Scale), F7/F8 "
                    "(Transpose -/+ 1 Semitone), Esc "
                    "(Quit)\n"
                    "Current Note: [" +
                    scl::base_notes[current_scale[key]] + std::to_string(target_octave) +
                    "]\n"
                    "Scale: [" +
                    scl::base_notes[current_scale[0]] + " " + scl::display_scale(scale) +
                    "]\n"
                    "Mute Button: [" +
                    (muted ? "PRESSED" : "UNPRESSED") + "]\n";

                setText(buffer);
                if (!muted) {
                    key = (ch % num_of_notes_in_octave);
                    int octave_shift = target_octave - BASE_OCTAVE;
                    float frequency =
                        scl::base_freqs[current_scale[key]] * std::pow(2.0f, octave_shift);
                    state_.request_note(frequency);
                }
                break;
            }

            case SDLK_UP: {
                // Increase volume (clamp to 1.0)
                float v = state_.vol.load(std::memory_order_relaxed);
                state_.vol.store(std::min(1.0f, v + 0.05f), std::memory_order_relaxed);
                break;
            }

            case SDLK_DOWN: {
                // Decrease volume (clamp to 0.0)
                float v = state_.vol.load(std::memory_order_relaxed);
                state_.vol.store(std::max(0.0f, v - 0.05f), std::memory_order_relaxed);
                break;
            }

            case SDLK_RIGHT: {
                // +1 octave
                target_octave++;
                break;
            }

            case SDLK_LEFT: {
                // -1 octave
                target_octave--;
                break;
            }

            default:
                break;
            }
        }
    }
}

void UI::setText(const std::string &s) {
    if (s == text)
        return;
    text = s;
    rebuildTexture();
}

void UI::draw() {
    if (!textTexture)
        return;

    SDL_FRect dst_rect = {0, 0, (float)texW, (float)texH};

    /* as you can see from this, rendering draws over whatever was drawn before it. */
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE); /* black, full alpha */
    SDL_RenderClear(renderer);                                   /* start with a blank canvas. */

    SDL_RenderTexture(renderer, textTexture, nullptr, &dst_rect);

    SDL_RenderPresent(renderer); /* put it all on the screen! */
}

UI::~UI() {
    if (font) {
        TTF_CloseFont(font);
    }
    TTF_Quit();

    if (textTexture) {
        SDL_DestroyTexture(textTexture);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    exit(0);
}

void UI::rebuildTexture() {
    if (textTexture) {
        SDL_DestroyTexture(textTexture);
        textTexture = nullptr;
    }

    if (text.empty())
        return;

    SDL_Color textColor = {255, 255, 255, SDL_ALPHA_OPAQUE};
    SDL_Surface *textSurface = TTF_RenderText_Blended_Wrapped(font, text.c_str(), 0, textColor, 0);
    if (!textSurface) {
        SDL_Log("Failed to create text surface: %s\n", SDL_GetError());
        return;
    }

    textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    texW = textSurface->w;
    texH = textSurface->h;
    SDL_DestroySurface(textSurface);
}
