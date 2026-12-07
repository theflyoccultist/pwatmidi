#pragma once
#include <atomic>

constexpr int DEFAULT_RATE = 44100;
constexpr int DEFAULT_CHANNELS = 2;

constexpr float NOTE_DURATION_SEC = 0.5f;
constexpr uint32_t DURATION_SAMPLES = static_cast<uint32_t>(DEFAULT_RATE * NOTE_DURATION_SEC);

struct AudioState {
    std::atomic<float> freq{523.3f};
    std::atomic<bool> is_muted{true};
    std::atomic<float> vol{0.8f};
    std::atomic<uint32_t> samples_remaining{0};

    void request_note(float frequency) {
        freq.store(frequency, std::memory_order_relaxed);
        samples_remaining.store(DURATION_SAMPLES, std::memory_order_relaxed);
        is_muted.store(false, std::memory_order_relaxed);
    }
};
