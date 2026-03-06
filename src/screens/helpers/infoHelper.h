#pragma once
#include <GxEPD2_BW.h>

void drawBar(GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> &display, int x, int y, int w, int h, float p) ;
void drawDegree(GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> &display, int deg, int x, int y, bool bg, int pos);

String formatDate(long ts);
String formatTime(long ts);