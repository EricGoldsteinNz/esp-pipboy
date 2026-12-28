#pragma once

#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

void drawRect(lv_obj_t *parent, int x, int y, int width, int height, lv_color_t fill);

lv_obj_t *create_topLevelMenuItem(lv_obj_t *parent, const char *title, const int display_menu_x);

void drawtopLevelMenu(lv_obj_t *parent, int selectedItem);

lv_obj_t *create_subTitleMenuItem(lv_obj_t *parent, const char *title, const int display_menu_x, lv_color_t color);

void drawHealthBar(lv_obj_t *parent, int x, int y, int percent);

void drawINVItemStatsInstance(lv_obj_t *parent, int y, char *title, char *value);

void drawSTAT(lv_obj_t *parent);

void drawINV(lv_obj_t *parent);

void drawDATA(lv_obj_t *parent);

void drawMAP(lv_obj_t *parent);

void drawRADIO(lv_obj_t *parent);

void ui_init(void);

#ifdef __cplusplus
}
#endif
