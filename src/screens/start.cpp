#include <GxEPD2_BW.h>
#include <string.h>
#include "images/start.h"
#include "utils/display.h"

void startScreen(GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> &display) {
    int width = display.width();
    
    display.setFullWindow();
    display.firstPage();

    do {
        drawFlippedBitmap(display, start_bits, 0, 0, width, display.height(), GxEPD_BLACK);
    } while(display.nextPage());
}