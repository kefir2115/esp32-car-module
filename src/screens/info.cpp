#include <GxEPD2_BW.h>
#include <string.h>
#include <Fonts/FreeMono12pt7b.h>
#include <Fonts/FreeMonoBold18pt7b.h>
#include <Fonts/FreeMonoBoldOblique24pt7b.h>

#include "utils/display.h"
#include "screens/helpers/infoHelper.h"
#include "screens/helpers/State.h"

#include "images/bluetooth.h"

void infoScreen(GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> &display) {
    int width = display.width();
    int height = display.height();
    
    display.setPartialWindow(0, 0, display.width(), display.height());
    display.firstPage();

    do {
        State s = State::getState();

        int barWidth = 150;
        display.drawRect(0, 0, width, height, GxEPD_WHITE);

        display.setFont(&FreeMono12pt7b);
        renderText(display, "FUEL", width / 4, height - 80, false, 0);
        renderText(display, "LOAD", width - width / 4, height - 80, false, 0);
        renderText(display, "kmh", width / 4, height - 180, false, 0);
        renderText(display, "rpm", width - width / 4, height - 180, false, 0);

        // DYNAMIC RENDER
        
        drawBar(display, width / 4 - barWidth / 2, height - 50, barWidth, 20, s.getFuel());
        drawBar(display, width - width / 4 - barWidth / 2, height - 50, barWidth, 20, s.getLoad());
        
        display.setFont(&FreeMono12pt7b);
        renderText(display, formatDate(s.getEpoch()), 10, 40, false, -1);

        display.setFont(&FreeMonoBold18pt7b);
        renderText(display, formatTime(s.getEpoch()), 10, 0, false, -1);
        drawDegree(display, s.getDeg(), width - 10, 0, false, 1);

        display.setFont(&FreeMonoBoldOblique24pt7b);
        drawDegree(display, s.getCarDeg(), width / 2, 20, false, 0);
        renderText(display, String(s.getSpeed()), width / 4, height / 2 - 12, false, 0);
        renderText(display, String(s.getRpm()), width - width / 4, height / 2 - 12, false, 0);

        drawFlippedBitmap(display, s.getBluetooth() ? bt_bits : bt_off_bits, 0, height-50, 50, 50, GxEPD_BLACK);
    } while(display.nextPage());
}