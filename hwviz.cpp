#include "hwviz.h"

HWVisualizer HWViz;
HWVisualizer::HWVisualizer() : stream(nullptr), watch_count(0), state_mask(0) {}

void HWVisualizer::begin(Stream* data_stream) {
    this->stream = data_stream;
}

void HWVisualizer::watch(uint8_t pin) {
    if (watch_count < MAX_WATCHED_PINS) {
        pins[watch_count] = pin;
        watch_count++;
    }
}

void HWVisualizer::watch(std::initializer_list<uint8_t> pinList) {
    for (uint8_t pin : pinList) {
        if (watch_count < MAX_WATCHED_PINS) {
            pins[watch_count] = pin;
            watch_count++;
        }
    }
}

void HWVisualizer::pump() {
    if (!stream || watch_count == 0) return;

    state_mask = 0;
    
    // Pack hardware states into the 16-bit mask
    for (uint8_t i = 0; i < watch_count; i++) {
        if (digitalRead(pins[i])) {
            state_mask |= (1U << i);
        }
    }

    // Blast the 4-byte frame: Sync 'V', Sync 'Z', Low Byte, High Byte
    stream->write('V');
    stream->write('Z');
    stream->write((uint8_t)(state_mask & 0xFF));       
    stream->write((uint8_t)((state_mask >> 8) & 0xFF));
}