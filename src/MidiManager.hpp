#pragma once

#include <cstdint>
#include <vector>
#include <string>

struct MidiEvent {
    double time;
    bool on;
    uint8_t note;
    uint8_t velocity;
};

namespace MidiManager {

void saveMidi(const std::string &path, std::vector<MidiEvent> ev, double bpm = 120.0,
              int ppq = 480);

} // namespace MidiManager
