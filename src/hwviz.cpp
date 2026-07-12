#include "hwviz.h"

HWVisualizer HWViz;
HWVisualizer::HWVisualizer() : stream(nullptr), watch_count(0) {}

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

    stream->write('V');
    stream->write('A');

    for (uint8_t i = 0; i < watch_count; i++) {
        uint16_t analog_val = analogRead(pins[i]); 
        
        // Split the 16-bit int into two 8-bit bytes
        uint8_t low_byte = (uint8_t)(analog_val & 0xFF);
        uint8_t high_byte = (uint8_t)((analog_val >> 8) & 0xFF);
        
        stream->write(low_byte);
        stream->write(high_byte);
    }
}