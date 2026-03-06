#ifndef LV_CONF_H
#define LV_CONF_H

/*====================
   Graphical settings
 *====================*/
#define LV_HOR_RES_MAX          792     // your display width
#define LV_VER_RES_MAX          272     // your display height
#define LV_COLOR_DEPTH          16      // 16-bit color (RGB565)

/*====================
   Memory settings
 *====================*/
#define LV_MEM_CUSTOM            0
#define LV_MEM_SIZE             (16 * 1024)   // 16 KB RAM for LVGL (small for ESP32)
#define LV_MEM_ATTR
#define LV_MEM_ADR              0
#define LV_MEM_AUTO_DEFRAG      1

/*====================
   Font settings
 *====================*/
#define LV_COLOR_DEPTH 1
#define LV_TICK_CUSTOM 1
#define LV_USE_LOG 0

#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_DEFAULT &lv_font_montserrat_16
#define LV_ATTRIBUTE_LARGE_CONST   ICACHE_RODATA_ATTR   // store fonts in flash
#define LV_ATTRIBUTE_MEM_ALIGN
#define LV_USE_LABEL 1
#define LV_USE_THEME_DEFAULT 0

/*====================
   Feature usage
 *====================*/
#define LV_USE_ARC               1
#define LV_USE_BAR               1
#define LV_USE_LABEL             1
#define LV_USE_BTN               1
#define LV_USE_SLIDER            1
#define LV_USE_IMG               1
#define LV_USE_WIN               1

/*====================
   Optional settings
 *====================*/
#define LV_COLOR_SCREEN_TRANSP   0

#endif /*LV_CONF_H*/
