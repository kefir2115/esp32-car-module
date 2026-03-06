#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <SPIFFS.h>
#include "wifi.h"

AsyncWebServer server(80);
String buffer;
long lastRaw = -1;
const size_t maxSize = 4096;

LogServer& LogServer::get() {
    static LogServer instance;
    return instance;
}

void LogServer::begin(const char* apName, const char* apPass) {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(apName, apPass);
    
    Serial.println(WiFi.softAPIP());

    if (!SPIFFS.begin(true)) {
        Serial.println("SPIFFS mount failed");
    }

    server.on("/logs", HTTP_GET, [](AsyncWebServerRequest *req) {
        bool raw = req->hasArg("raw");
        if(raw) {
            int64_t time = atol(req->arg("time").c_str());
            req->send(200, "text/plain", buffer);

            Serial.println(time);

            struct timeval tv;
            tv.tv_sec = time;
            
            buffer = "";
            lastRaw = time;

            settimeofday(&tv, nullptr);

            return;
        }
        req->send(SPIFFS, "/page.html");
    });
    server.begin();
}

void LogServer::write(const String& msg) {
    buffer += String(time(nullptr)) + " LOG " + msg + "\n";
    if (buffer.length() > maxSize) {
        buffer.remove(0, buffer.length() - maxSize);
    }
}