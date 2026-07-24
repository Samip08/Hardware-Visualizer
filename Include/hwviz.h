#ifndef HWVIZ_H  
#define HWVIZ_H

#include <Arduino.h> 
#include <initializer_list> 

#define MAX_WATCHED_PINS 16
#define MAX_HIGH_PRIORITY 4

class HWVisualizer {
private:
    Stream* stream; 
    uint8_t high_pins[MAX_HIGH_PRIORITY];
    uint8_t normal_pins[MAX_WATCHED_PINS];
    uint16_t high_values[MAX_HIGH_PRIORITY];
    uint16_t normal_values[MAX_WATCHED_PINS];
    uint8_t high_count;
    uint8_t normal_count;
    uint8_t normal_index;

public:
    HWVisualizer();
    void begin(Stream* data_stream);
    void watch(std::initializer_list<uint8_t> highPriority, std::initializer_list<uint8_t> normalPriority = {});  
    void pump(); // Blasts the 'V' 'A' sync bytes followed by 2 bytes per watched pin
};
extern HWVisualizer HWViz;
#endif