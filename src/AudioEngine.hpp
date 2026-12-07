#pragma once

#include <array>
#include "AudioState.hpp"
#include "EventQueue.hpp"

#include <spa/param/audio/format-utils.h>

#include <pipewire/pipewire.h>

constexpr double M_PI_M2(M_PI + M_PI);

class AudioEngine {
  public:
    explicit AudioEngine(SpscQueue<256> &audioQueue, AudioState &state);
    ~AudioEngine();

    void run();

    AudioEngine(const AudioEngine &) = delete;
    AudioEngine &operator=(const AudioEngine &) = delete;

    AudioEngine(AudioEngine &&) = delete;
    AudioEngine &operator=(AudioEngine &&) = delete;

  private:
    static void on_process(void *userdata);
    static const struct pw_stream_events stream_events;
    void process_audio();

    pw_main_loop *loop_ = nullptr;
    pw_stream *stream_ = nullptr;
    double accumulator_{};
    SpscQueue<256> &audioQueue_;
    AudioState &state_;

    std::array<const struct spa_pod *, 1> params{};

    std::array<int16_t, 1024> buffer{};
    struct spa_pod_builder b{};
};
