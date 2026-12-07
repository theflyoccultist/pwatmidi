#pragma once

#include "MidiManager.hpp"
#include <array>
#include <atomic>
#include <cstddef>
#include <type_traits>

template <std::size_t Capacity> class SpscQueue {
    static_assert((Capacity & (Capacity - 1)) == 0, "Capacity must be a power of two");
    static_assert(std::is_trivially_copyable_v<MidiEvent>);

  public:
    bool try_push(const MidiEvent &event) noexcept {
        const auto head = head_.load(std::memory_order_relaxed);
        const auto tail = tail_.load(std::memory_order_acquire);

        if (head - tail == Capacity) {
            return false; // Queue full
        }

        buffer_[head % Capacity] = event;
        head_.store(head + 1, std::memory_order_release);
        return true;
    }

    bool try_pop(MidiEvent &event) noexcept {
        const auto tail = tail_.load(std::memory_order_relaxed);
        const auto head = head_.load(std::memory_order_acquire);

        if (tail == head) {
            return false; // Queue empty
        }

        event = buffer_[tail % Capacity];
        tail_.store(tail + 1, std::memory_order_release);
        return true;
    }

  private:
    std::array<MidiEvent, Capacity> buffer_{};

    alignas(64) std::atomic<std::size_t> head_{0};
    alignas(64) std::atomic<std::size_t> tail_{0};
};
