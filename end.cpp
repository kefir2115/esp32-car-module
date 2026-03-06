#include <GxEPD2_BW.h>
#include <string.h>
#include <Fonts/FreeMonoBold18pt7b.h>
#include "images/eren.h"
#include "utils/display.h"

void endScreen(GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> &display) {
    int width = display.width();
    
    display.setFullWindow();
    display.firstPage();

    do {
        display.drawBitmap(0, 0, eren_bitmap_bits, width, display.height(), GxEPD_BLACK);

        display.setFont(&FreeMonoBold18pt7b);
        display.setTextColor(GxEPD_BLACK);

        renderText(display, "123,456 Km", width - 20, 10, false, 1);
        renderText(display, "342Km left", width - 20, 60, false, 1);
    } while(display.nextPage());
}