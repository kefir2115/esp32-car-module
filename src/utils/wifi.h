#pragma once
#include <Arduino.h>

class LogServer {
public:
    static LogServer& get();
    void begin(const char* apName, const char* apPass);
    void write(const String& msg);
};