#include <cstdlib>
#include <ncurses.h>
#include "AudioState.hpp"
#include "EventQueue.hpp"

class UI {
  public:
    explicit UI(SpscQueue<256> &audioQueue, AudioState &state);
    UI(UI &&) = delete;
    UI(const UI &) = delete;
    UI &operator=(UI &&) = delete;
    UI &operator=(const UI &) = delete;

    void run();
    static void finish(int sig);

    ~UI();

  private:
    int num{};
    SpscQueue<256> &audioQueue_;
    AudioState &state_;
};
