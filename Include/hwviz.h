#ifndef HWVIZ_H  //include guards to prevent multiple inclusion of this header file
#define HWVIZ_H

#include <Arduino.h> 
#include <initializer_list> // allows multiple input sequence to the watch function

#define MAX_WATCHED_PINS 16

class HWVisualizer {
private:
    Stream* stream;  //pointer to parent class, allows USB, UART or WIFI
    uint8_t pins[MAX_WATCHED_PINS]; //values only 0 to 255
    uint8_t watch_count;
    uint16_t state_mask; // show state array

public:
    HWVisualizer();
    void begin(Stream* data_stream);
    void watch(uint8_t pin); // watch a single pin
    void watch(std::initializer_list<uint8_t> pinList);  //watch all the listed pins
    void pump(); // checks the status of all the declared pins and sends the 4-byte frame to the stream
};
extern HWVisualizer HWViz;
#endif