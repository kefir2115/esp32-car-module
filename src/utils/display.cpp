#include "utils/display.h"
#include <string>

uint8_t reverseByte(uint8_t b) {
    b = (b & 0xF0) >> 4 | (b & 0x0F) << 4;
    b = (b & 0xCC) >> 2 | (b & 0x33) << 2;
    b = (b & 0xAA) >> 1 | (b & 0x55) << 1;
    return b;
}

void drawFlippedBitmap(GxEPD2_BW<GxEPD2_579_GDEY0579T93,
                     GxEPD2_579_GDEY0579T93::HEIGHT> &display,
                     const uint8_t *bitmap, int16_t x, int16_t y,
                     int16_t w, int16_t h, uint16_t color)
{
    size_t len = ((w + 7) / 8) * h;
    uint8_t *flipped = (uint8_t *)malloc(len);
    if (!flipped) return;

    for (size_t i = 0; i < len; i++) {
        flipped[i] = reverseByte(pgm_read_byte(&bitmap[i]));
    }

    display.drawBitmap(x, y, flipped, w, h, color);
    free(flipped);
}

int renderText(GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> &display, String str, int x, int y, bool bg, int pos) {
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(str, 0, 0, &x1, &y1, &w, &h);

  int wdisp = pos == -1 ? 0 : pos == 0 ? -w / 2 : -w;

  if(bg) display.fillRect(x - 10 + wdisp, y - 10, w + 20, h + 20, GxEPD_WHITE);

  display.setCursor(x + wdisp, y + h);
  display.print(str);

  return x + wdisp;
}

int getTextWidth(GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> &display, String str) {
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(str, 0, 0, &x1, &y1, &w, &h);

  return w;
}