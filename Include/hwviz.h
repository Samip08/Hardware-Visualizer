#ifndef HWVIZ_H  
#define HWVIZ_H

#include <Arduino.h> 
#include <initializer_list> 

#define MAX_WATCHED_PINS 16

class HWVisualizer {
private:
    Stream* stream; 
    uint8_t pins[MAX_WATCHED_PINS]; 
    uint8_t watch_count;

public:
    HWVisualizer();
    void begin(Stream* data_stream);
    void watch(uint8_t pin); 
    void watch(std::initializer_list<uint8_t> pinList);  
    void pump(); // Blasts the 'V' 'A' sync bytes followed by 2 bytes per watched pin
};
extern HWVisualizer HWViz;
#endif