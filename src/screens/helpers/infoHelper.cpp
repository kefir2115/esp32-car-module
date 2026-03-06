#include <GxEPD2_BW.h>
#include "utils/display.h"

#include <ctime>
#include <string>
#include <cmath>
#include "screens/helpers/State.h"

#include <Fonts/FreeMono12pt7b.h>
#include <Fonts/FreeMonoBold18pt7b.h>
#include <Fonts/FreeMonoBoldOblique24pt7b.h>

void drawBar(GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> &display, int x, int y, int w, int h, float p)
{
    display.drawRoundRect(x, y, w, h, h / 2, GxEPD_BLACK);

    display.fillRoundRect(x, y, w * p, h, h / 2, GxEPD_BLACK);
}

void drawDegree(GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> &display, int deg, int x, int y, bool bg, int pos)
{
    int16_t x1, y1;
    uint16_t w, h;

    int x2 = renderText(display, String(deg) + " C", x, y, bg, pos);
    display.getTextBounds(String(deg), 0, 0, &x1, &y1, &w, &h);

    for (int i = 0; i < 3; i++)
        display.drawCircle(x2 + w + h / 1.5, y + h / 4, h / 4 + i, GxEPD_BLACK);
}

String daySuffix(int d)
{
    if (d % 10 == 1 && d % 100 != 11)
        return "st";
    if (d % 10 == 2 && d % 100 != 12)
        return "nd";
    if (d % 10 == 3 && d % 100 != 13)
        return "rd";
    return "th";
}

String formatDate(long ts)
{
    time_t t = ts;
    struct tm *tm_info = localtime(&t);

    char buf[32];

    // weekday + day + suffix + month
    const char *months[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

    const char *weekdays[] = {
        "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

    int day = tm_info->tm_mday;

    String result = weekdays[tm_info->tm_wday];
    result += " " + String(day) + daySuffix(day);
    result += " ";
    result += months[tm_info->tm_mon];
    result += " " + String(tm_info->tm_year);

    return result;
}

String formatTime(long ts)
{
    time_t t = ts;
    struct tm *tm_info = localtime(&t);

    int hour = tm_info->tm_hour;
    int min = tm_info->tm_min;

    bool pm = hour >= 12;
    hour = hour % 12;
    if (hour == 0)
        hour = 12;

    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d %s", hour, min, pm ? "PM" : "AM");
    return String(buf);
}