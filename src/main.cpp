#include <Arduino.h>
#include <GxEPD2_BW.h>
#include <string.h>
#include <Fonts/FreeMonoBold18pt7b.h>
#include "utils/display.h"
#include "screens/start.h"
#include "screens/end.h"
#include "screens/info.h"
#include "screens/helpers/infoHelper.h"
#include "screens/helpers/State.h"
#include "utils/ble.h"
#include "utils/wifi.h"

GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> display(GxEPD2_579_GDEY0579T93(5, 17, 16, 4));

uint width = 792;
uint height = 272;

void setup() {
  Serial.begin(115200);
    LogServer::get().begin("Twingo skibidi", "super-secret-pswrd");

  initBLE();

  SPI.begin(18, -1, 23, 5);
  display.init(115200, true, 2, false);

  display.setRotation(0);

  display.setFont(&FreeMonoBold18pt7b);
  display.setTextColor(GxEPD_BLACK);

  startScreen(display);
  delay(1000);
  // endScreen(display);
}

void loop() {
  LogServer::get().write("tick");

  delay(1000);

  State::getState().setEpoch(time(nullptr));
  State::getState().setBluetooth(!State::getState().getBluetooth());

  infoScreen(display);
}