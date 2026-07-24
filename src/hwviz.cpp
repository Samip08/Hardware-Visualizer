#include "hwviz.h"

HWVisualizer HWViz;

HWVisualizer::HWVisualizer() : stream(nullptr), high_count(0), normal_count(0), normal_index(0) {
    for (int i = 0; i < MAX_HIGH_PRIORITY; i++) high_values[i] = 0;
    for (int i = 0; i < MAX_WATCHED_PINS; i++) normal_values[i] = 0;
}

void HWVisualizer::begin(Stream* data_stream) {
    this->stream = data_stream;
}

void HWVisualizer::watch(std::initializer_list<uint8_t> highPriority, std::initializer_list<uint8_t> normalPriority) {
    high_count = 0;
    for (uint8_t pin : highPriority) {
        if (high_count < MAX_HIGH_PRIORITY) {
            high_pins[high_count++] = pin;
        }
    }
    
    normal_count = 0;
    for (uint8_t pin : normalPriority) {
        if (normal_count < MAX_WATCHED_PINS) {
            normal_pins[normal_count++] = pin;
        }
    }
}

void HWVisualizer::pump() {
    if (!stream || (high_count == 0 && normal_count == 0)) return;

    // Read high priority pins every cycle
    for (uint8_t i = 0; i < high_count; i++) {
        high_values[i] = analogRead(high_pins[i]);
    }

    // Read one normal priority pin per cycle (round-robin)
    if (normal_count > 0) {
        normal_values[normal_index] = analogRead(normal_pins[normal_index]);
        normal_index = (normal_index + 1) % normal_count;
    }

    stream->write('V');
    stream->write('A');

    // Send high priority values
    for (uint8_t i = 0; i < high_count; i++) {
        uint8_t low_byte = (uint8_t)(high_values[i] & 0xFF);
        uint8_t high_byte = (uint8_t)((high_values[i] >> 8) & 0xFF);
        stream->write(low_byte);
        stream->write(high_byte);
    }

    // Send normal priority values
    for (uint8_t i = 0; i < normal_count; i++) {
        uint8_t low_byte = (uint8_t)(normal_values[i] & 0xFF);
        uint8_t high_byte = (uint8_t)((normal_values[i] >> 8) & 0xFF);
        stream->write(low_byte);
        stream->write(high_byte);
    }
}