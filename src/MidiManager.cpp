#include "MidiManager.hpp"
#include <fstream>
#include <algorithm>
#include <cmath>

namespace MidiManager {

static void writeVLQ(std::vector<uint8_t> &out, uint32_t v) {
    uint8_t buf[5];
    int n = 0;
    buf[n++] = v & 0x7F;
    while (v >>= 7)
        buf[n++] = (v & 0x7F) | 0x80;
    while (n--)
        out.push_back(buf[n]);
}

void saveMidi(const std::string &path, std::vector<MidiEvent> ev, double bpm, int ppq) {
    std::ranges::sort(ev, [](auto &a, auto &b) {
        return a.time < b.time || (a.time == b.time && !a.on && b.on);
    });

    std::vector<uint8_t> trk;
    uint32_t us = uint32_t(60'000'000.0 / bpm);
    trk.insert(trk.end(),
               {0x00, 0xFF, 0x51, 0x03, uint8_t(us >> 16), uint8_t(us >> 8), uint8_t(us)});

    uint32_t last = 0;
    for (auto &e : ev) {
        uint32_t tick = uint32_t(std::llround(e.time * bpm / 60.0 * ppq));
        writeVLQ(trk, tick - last);
        last = tick;
        trk.push_back(e.on ? 0x90 : 0x80);
        trk.push_back(e.note);
        trk.push_back(e.on ? e.velocity : 0);
    }
    trk.insert(trk.end(), {0x00, 0xFF, 0x2F, 0x00});

    std::ofstream f(path, std::ios::binary);
    auto be32 = [&](uint32_t v) {
        for (int s = 24; s >= 0; s -= 8)
            f.put(char(v >> s));
    };
    auto be16 = [&](uint16_t v) {
        f.put(char(v >> 8));
        f.put(char(v));
    };
    f.write("MThd", 4);
    be32(6);
    be16(0);
    be16(1);
    be16(ppq);

    f.write("MTrK", 4);
    be32(uint32_t(trk.size()));

    f.write(reinterpret_cast<const char *>(trk.data()), trk.size());
}

} // namespace MidiManager
