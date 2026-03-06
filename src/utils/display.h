#include <Arduino.h>
#include <GxEPD2_BW.h>

uint8_t reverseByte(uint8_t b);
void drawFlippedBitmap(GxEPD2_BW<GxEPD2_579_GDEY0579T93,
                     GxEPD2_579_GDEY0579T93::HEIGHT> &display,
                     const uint8_t *bitmap, int16_t x, int16_t y,
                     int16_t w, int16_t h, uint16_t color);

int renderText(GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> &display, String str, int x, int y, bool bg = false, int pos = -1);

int getTextWidth(GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> &display, String str);