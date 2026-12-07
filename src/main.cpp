#include "AudioEngine.hpp"
#include "UI.hpp"
#include <functional>
#include <thread>
#include "EventQueue.hpp"

void runUI(SpscQueue<256> &audioQueue, AudioState &shared_state) {
    UI ui(audioQueue, shared_state);
    ui.run();
}

void runAudio(SpscQueue<256> &audioQueue, AudioState &shared_state) {
    AudioEngine audio(audioQueue, shared_state);
    audio.run();
}

int main(int argc, char *argv[]) {
    pw_init(&argc, &argv);

    SpscQueue<256> audioQueue;
    AudioState shared_state;
    std::jthread uiThread(runUI, std::ref(audioQueue), std::ref(shared_state));
    std::jthread audioThread(runAudio, std::ref(audioQueue), std::ref(shared_state));

    return 0;
}
