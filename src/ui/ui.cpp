#include "ui.h"
#include "lang_images.h"
#include "pipboyconfig.h"
#include "esp_log.h"
//SD Card
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#include "driver/sdmmc_host.h"
#include "driver/sdspi_host.h"
#include "cJSON.h"
#include "SDfunctions.h"

using std::string;

#define MOUNT_POINT "/sdcard"

static const char *TAG = "PIPBOY";

bool debug_mode = true;

/*
 * TODO Feature List
 * Pull all attributes from config file
 * MAP screen
 * RADIO screen
 * Play music on Speaker
 */

#define CELL_HEIGHT     46
#define FADE_TIME_MS    400
#define FADE_STAGGER_MS 110

#define Light_green 0x31BA10
#define Dark_green 0x004D08 

#define SCREEN_HEIGHT 320
#define SCREEN_WIDTH 480

lv_obj_t * scr_Base;
lv_obj_t * TL_STAT;
lv_obj_t * TL_INV;

//Fonts
LV_FONT_DECLARE(Monofonto_10);
LV_FONT_DECLARE(Monofonto_12);
LV_FONT_DECLARE(Monofonto_14);
LV_FONT_DECLARE(Monofonto_16);
LV_FONT_DECLARE(Monofonto_18);
LV_FONT_DECLARE(Monofonto_20);

//Images
//Note that images should be generated in the format "CF_TRUE_COLOR_ALPHA"
//https://lvgl.io/tools/imageconverter
LV_IMG_DECLARE(vaultboy_140);
LV_IMG_DECLARE(STAT_gun);
LV_IMG_DECLARE(STAT_reticle);
LV_IMG_DECLARE(STAT_helmet);
LV_IMG_DECLARE(STAT_shield);
LV_IMG_DECLARE(STAT_bolt);
LV_IMG_DECLARE(STAT_radiation);
LV_IMG_DECLARE(INV_10mmPistol);
LV_IMG_DECLARE(MAP_test);



//========================POSITIONING VARIABLES=============================
//Please don't change these values unless you know what you are doing, changing them can alter the way the screen is displayed
const int display_menu_y = 8;
const int display_menu_drop = 20;
const int display_menu_STAT = 60;
const int display_menu_INV = 140;
const int display_menu_DATA = 210;
const int display_menu_MAP = 300;
const int display_menu_RADIO = 370;
static lv_point_t line_points1[4];
static lv_point_t line_points2[4];

//STAT tier two menu
const int display_menu_STAT_menu_y = 32;
const int display_menu_STAT_STATUS = 40;
const int display_menu_STAT_SPECIAL = 130;
const int display_menu_STAT_PERKS = 240;

//Default player variables
PIPBOYCONFIG pipboyconf;


//RADIO objects
lv_obj_t * songList;
static lv_obj_t * currentSong = NULL;

void drawRect(lv_obj_t *parent, int x, int y, int width, int height, lv_color_t fill){
    lv_obj_t * rect = lv_obj_create(parent);
    lv_obj_set_size(rect, width, height);
    lv_obj_set_pos(rect, x, y);
    lv_obj_set_style_bg_color(rect, fill, 0);
    lv_obj_set_style_radius(rect, 0, 0); //Remove Radius
    lv_obj_set_style_border_width(rect, 0, 0); // Remove border
    lv_obj_clear_flag(rect, LV_OBJ_FLAG_SCROLLABLE);
}

void STAT_clicked_cb(lv_event_t *e)
{
    ESP_LOGI(TAG,"Switched to STAT");
    lv_obj_clean(scr_Base);
    drawSTAT(scr_Base);
}

void INV_clicked_cb(lv_event_t *e)
{
    ESP_LOGI(TAG,"Switched to INV");
    lv_obj_clean(scr_Base);
    drawINV(scr_Base);
}

void DATA_clicked_cb(lv_event_t *e)
{
    ESP_LOGI(TAG,"Switched to DATA");
    lv_obj_clean(scr_Base);
    drawtopLevelMenu(scr_Base, display_menu_DATA);
    drawDATA(scr_Base);
}

void MAP_clicked_cb(lv_event_t *e)
{
    ESP_LOGI(TAG,"Switched to MAP");
    lv_obj_clean(scr_Base);
    drawtopLevelMenu(scr_Base, display_menu_MAP);
    drawMAP(scr_Base);
}

void RADIO_clicked_cb(lv_event_t *e)
{
    ESP_LOGI(TAG,"Switched to RADIO");
    lv_obj_clean(scr_Base);
    drawtopLevelMenu(scr_Base, display_menu_RADIO);
    drawRADIO(scr_Base);
}

lv_obj_t *create_topLevelMenuItem(lv_obj_t *parent, const char *title, const int display_menu_x)
{
    lv_obj_t *lbltitle = lv_label_create(parent);
    lv_label_set_text(lbltitle, title);
    lv_obj_set_style_text_align(lbltitle, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_add_flag(lbltitle, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_pad_bottom(lbltitle, 10, 0);
    lv_obj_align(lbltitle, LV_ALIGN_TOP_LEFT, display_menu_x, display_menu_y);
    lv_obj_set_style_text_font(lbltitle, &Monofonto_20, 0);
    lv_obj_set_style_text_color(lbltitle, lv_color_hex(Light_green), 0);
    return lbltitle;
}

void drawtopLevelMenu(lv_obj_t *parent, int selectedItem){

    //Draw labels
    TL_STAT = create_topLevelMenuItem(parent, "STAT", display_menu_STAT);
    lv_obj_add_event_cb(TL_STAT, STAT_clicked_cb, LV_EVENT_CLICKED, NULL);
    TL_INV = create_topLevelMenuItem(parent, "INV", display_menu_INV);
    lv_obj_add_event_cb(TL_INV, INV_clicked_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *TL_DATA = create_topLevelMenuItem(parent, "DATA", display_menu_DATA);
    lv_obj_add_event_cb(TL_DATA, DATA_clicked_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *TL_MAP = create_topLevelMenuItem(parent, "MAP", display_menu_MAP);
    lv_obj_add_event_cb(TL_MAP, MAP_clicked_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *TL_RADIO = create_topLevelMenuItem(parent, "RADIO", display_menu_RADIO);
    lv_obj_add_event_cb(TL_RADIO, RADIO_clicked_cb, LV_EVENT_CLICKED, NULL);

    int menuItemWidth = 0;
    switch (selectedItem){
        case display_menu_RADIO:
            menuItemWidth = 55;
            break;
        case display_menu_MAP:
            menuItemWidth = 33;
            break;
        case display_menu_DATA:
            menuItemWidth = 44;
            break;
        case display_menu_INV:
            menuItemWidth = 33;
            break;
        default: // display_menu_STAT
            menuItemWidth = 44;
            break;
    }

    line_points1[0].x = 0;
    line_points1[0].y = display_menu_y + display_menu_drop;
    line_points1[1].x = selectedItem - 10;
    line_points1[1].y = display_menu_y + display_menu_drop; 
    line_points1[2].x = selectedItem - 10;
    line_points1[2].y = display_menu_y + display_menu_drop - 10;
    line_points1[3].x = selectedItem - 2;
    line_points1[3].y = display_menu_y + display_menu_drop - 10;

    line_points2[0].x = selectedItem + menuItemWidth + 2;
    line_points2[0].y = display_menu_y + display_menu_drop - 10;
    line_points2[1].x = selectedItem + menuItemWidth + 10;
    line_points2[1].y = display_menu_y + display_menu_drop - 10;
    line_points2[2].x = selectedItem + menuItemWidth + 10;
    line_points2[2].y = display_menu_y + display_menu_drop;
    line_points2[3].x = SCREEN_WIDTH;
    line_points2[3].y = display_menu_y + display_menu_drop;

    /* 2. Configure line style */
    static lv_style_t style_line;
    lv_style_init(&style_line);
    lv_style_set_line_width(&style_line, 2);
    lv_style_set_line_color(&style_line, lv_color_hex(Light_green));
    //lv_style_set_line_rounded(&style_line, true);

    /* 3. Create the line objects and apply points and style */
    lv_obj_t * line1 = lv_line_create(parent);
    lv_line_set_points(line1, line_points1, 4);
    lv_obj_add_style(line1, &style_line, 0);

    lv_obj_t * line2 = lv_line_create(parent);
    lv_line_set_points(line2, line_points2, 4);
    lv_obj_add_style(line2, &style_line, 0);
  
}

lv_obj_t *create_subTitleMenuItem(lv_obj_t *parent, const char *title, const int display_menu_x, lv_color_t color)
{
    lv_obj_t *lbltitle = lv_label_create(parent);
    lv_label_set_text(lbltitle, title);
    lv_obj_set_style_pad_bottom(lbltitle, 10, 0);
    lv_obj_align(lbltitle, LV_ALIGN_TOP_LEFT, display_menu_x, display_menu_STAT_menu_y);
    lv_obj_set_style_text_font(lbltitle, &Monofonto_18, 0);
    lv_obj_set_style_text_color(lbltitle, color, 0);
    return lbltitle;
}

void drawHealthBar(lv_obj_t *parent, int x, int y, int percent){
    //TODO implement percentage fill. Two rectangles is probably the easiest way to do this
    drawRect(parent,x,y,30,6,lv_color_hex(Light_green));
}

static void loadImage(lv_obj_t *parent, const void *src, int x, int y){
    lv_obj_t * img = lv_img_create(parent);
    lv_img_set_src(img, src);
    lv_obj_align(img, LV_ALIGN_TOP_LEFT, x, y);
}

lv_obj_t *create_WeaponDisplayText(lv_obj_t *parent, string title, int x, int y){
    lv_obj_t *lbltitle = lv_label_create(parent);
    lv_label_set_text(lbltitle, title.c_str());
    lv_obj_set_style_pad_bottom(lbltitle, 10, 0);
    lv_obj_align(lbltitle, LV_ALIGN_TOP_LEFT, x, y);
    lv_obj_set_style_text_font(lbltitle, &Monofonto_12, 0);
    lv_obj_set_style_text_color(lbltitle, lv_color_hex(Light_green), 0);
    return lbltitle;
}

lv_obj_t *create_FooterText(lv_obj_t *parent, string title, int x, int y){
    lv_obj_t *lbltitle = lv_label_create(parent);
    lv_label_set_text(lbltitle, title.c_str());
    lv_obj_set_style_pad_bottom(lbltitle, 10, 0);
    lv_obj_align(lbltitle, LV_ALIGN_TOP_LEFT, x, y);
    lv_obj_set_style_text_font(lbltitle, &Monofonto_14, 0);
    lv_obj_set_style_text_color(lbltitle, lv_color_hex(Light_green), 0);
    return lbltitle;
}

void drawSTAT(lv_obj_t *parent){
    drawtopLevelMenu(scr_Base, display_menu_STAT);
    //Draw subMenu
    create_subTitleMenuItem(parent, "STATUS", display_menu_STAT_STATUS, lv_color_hex(Light_green));
    create_subTitleMenuItem(parent, "SPECIAL", display_menu_STAT_SPECIAL, lv_color_hex(Dark_green));
    create_subTitleMenuItem(parent, "PERKS", display_menu_STAT_PERKS,lv_color_hex(Dark_green));

    //Draw VaultBoy
    lv_obj_t * imgVaultBoy = lv_gif_create(parent);
    lv_gif_set_src(imgVaultBoy, &vaultboy_140);
    lv_obj_align(imgVaultBoy, LV_ALIGN_TOP_LEFT, 197, 75);

    //Draw healthbars //TODO make these user settable
    drawHealthBar(parent, 215, 66, 100);
    drawHealthBar(parent, 140, 135, 100);
    drawHealthBar(parent, 140, 200, 100);
    drawHealthBar(parent, 300, 135, 100);
    drawHealthBar(parent, 300, 200, 100);
    drawHealthBar(parent, 215, 220, 100);

    //Draw Weapon details
    drawRect(parent,136,235,50,40,lv_color_hex(Dark_green));
    drawRect(parent,190,235,20,40,lv_color_hex(Dark_green));
    drawRect(parent,220,235,40,40,lv_color_hex(Dark_green));
    drawRect(parent,264,235,20,40,lv_color_hex(Dark_green));
    drawRect(parent,288,235,20,40,lv_color_hex(Dark_green));
    drawRect(parent,312,235,20,40,lv_color_hex(Dark_green));
    loadImage(parent, &STAT_gun, 140, 241);
    loadImage(parent, &STAT_reticle, 192, 240);
    create_WeaponDisplayText(parent, "18", 194, 261);
    loadImage(parent, &STAT_helmet, 226, 243);
    loadImage(parent, &STAT_shield, 267, 240);
    create_WeaponDisplayText(parent, "10", 268, 261);
    loadImage(parent, &STAT_bolt, 292, 240);
    create_WeaponDisplayText(parent, "20", 292, 261);
    loadImage(parent, &STAT_radiation, 313, 240); // TODO resize this image slightly smaller
    create_WeaponDisplayText(parent, "10", 316, 261);

    lv_obj_t *lblPlayerName = create_FooterText(parent, pipboyconf.player_name, 0, 284);
    lv_obj_set_width(lblPlayerName, SCREEN_WIDTH);
    lv_obj_set_style_text_align(lblPlayerName,LV_TEXT_ALIGN_CENTER,0);
    
    //Draw Footer
    drawRect(parent,5,304,115,16,lv_color_hex(Dark_green)); //HP background
    create_FooterText(parent, "HP "+pipboyconf.player_hp+"/"+pipboyconf.player_hp_max, 10, 305);
    drawRect(parent,125,304,230,16,lv_color_hex(Dark_green)); //Level background
    create_FooterText(parent, "Level " + pipboyconf.player_level, 130, 305);
    //XP bar frame TODO
    drawRect(parent,195,306,158,12,lv_color_hex(Light_green)); //XP bar fill
    drawRect(parent,360,304,115,16,lv_color_hex(Dark_green)); //AP background
    lv_obj_t *lblAP = create_FooterText(parent, "AP "+pipboyconf.player_ap+"/"+pipboyconf.player_ap, 400, 305);
    lv_obj_set_width(lblAP, 70);
    lv_obj_set_style_text_align(lblAP,LV_TEXT_ALIGN_RIGHT,0);

}


void drawINVListItem(lv_obj_t *parent, char *title, int y, bool selected){
    if(selected)drawRect(parent,4,y,150,20,lv_color_hex(Light_green));
    lv_obj_t *lbltitle = lv_label_create(parent);
    lv_label_set_text(lbltitle, title);
    lv_obj_align(lbltitle, LV_ALIGN_TOP_LEFT, 22, y+2);
    lv_obj_set_style_text_font(lbltitle, &Monofonto_16, 0);
    lv_obj_set_style_text_color(lbltitle, selected?lv_color_hex(0x000000):lv_color_hex(Light_green), 0);
}

void drawINVItemStatsInstance(lv_obj_t *parent, int y, char *title, char *value){
    drawRect(parent,270,y,180,18,lv_color_hex(Dark_green));
    lv_obj_t *lbltitle = lv_label_create(parent);
    lv_label_set_text(lbltitle, title);
    lv_obj_align(lbltitle, LV_ALIGN_TOP_LEFT, 280, y+1);
    lv_obj_set_style_text_font(lbltitle, &Monofonto_14, 0);
    lv_obj_set_style_text_color(lbltitle, lv_color_hex(Light_green), 0);

    lv_obj_t *lblvalue = lv_label_create(parent);
    lv_label_set_text(lblvalue, value);
    lv_obj_align(lblvalue, LV_ALIGN_TOP_LEFT, 280, y+1);
    lv_obj_set_width(lblvalue, 160);
    lv_obj_set_style_text_align(lblvalue,LV_TEXT_ALIGN_RIGHT,0);
    lv_obj_set_style_text_font(lblvalue, &Monofonto_14, 0);
    lv_obj_set_style_text_color(lblvalue, lv_color_hex(Light_green), 0);
}

static void RADIO_SongSelected_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target(e);
    if(code == LV_EVENT_CLICKED) {
        //ESP_LOGI(TAG,"Clicked: %s, SELECTED: %d", lv_label_get_text(obj), currentSong == obj);
        if(currentSong == obj) {
            currentSong = NULL;
        }
        else {
            currentSong = obj;
        }
        lv_obj_t * parent = lv_obj_get_parent(obj);
        uint32_t i;
        for(i = 0; i < lv_obj_get_child_cnt(parent); i++) {
            lv_obj_t * child = lv_obj_get_child(parent, i);
            if(child == currentSong) {
                lv_obj_add_state(child, LV_STATE_CHECKED);
                lv_label_set_long_mode(child, LV_LABEL_LONG_SCROLL_CIRCULAR);
                lv_obj_set_style_text_color(child, lv_color_hex(0x000000), 0); // Make text black
                lv_obj_set_style_bg_color(child, lv_color_hex(Light_green), 0);
                lv_obj_set_style_bg_opa(child, LV_OPA_COVER, LV_PART_MAIN);  
            }
            else {
                lv_obj_clear_state(child, LV_STATE_CHECKED);
                lv_label_set_long_mode(child, LV_LABEL_LONG_DOT);
                lv_obj_set_style_text_color(child, lv_color_hex(Light_green), 0); // Make text Fallout green
                lv_obj_set_style_bg_color(child, lv_color_hex(0x000000), 0);
                lv_obj_set_style_bg_opa(child, LV_OPA_TRANSP, LV_PART_MAIN);  
            }
        }
    }
}

void createRADIObutton(lv_obj_t *parent, char *title){
    //if(selected)drawRect(parent,4,y,150,20,lv_color_hex(Light_green));
    lv_obj_t *lbltitle = lv_label_create(parent);
    lv_obj_add_flag(lbltitle, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(lbltitle, RADIO_SongSelected_event_handler, LV_EVENT_CLICKED, NULL);
    lv_label_set_long_mode(lbltitle, LV_LABEL_LONG_DOT);
    // Lock height to 1 line (font line_height + top/bottom padding) so it doesn't wrap
    lv_obj_set_height(lbltitle, Monofonto_20.line_height + 16);
    lv_label_set_text(lbltitle, title);
    lv_obj_set_width(lbltitle, lv_pct(100));
    lv_obj_set_style_pad_ver(lbltitle, 8, 0); // Add vertical breathing room
    lv_obj_set_style_text_font(lbltitle, &Monofonto_20, 0); // Set the font size
    lv_obj_set_style_text_color(lbltitle, lv_color_hex(Light_green), 0); // Make it Fallout green
    
}

void drawINV(lv_obj_t *parent){
    drawtopLevelMenu(scr_Base, display_menu_INV);
    //Draw subMenu
    create_subTitleMenuItem(parent, "WEAPONS", display_menu_STAT_STATUS,lv_color_hex(Light_green));
    create_subTitleMenuItem(parent, "APPAREL", display_menu_STAT_SPECIAL, lv_color_hex(Dark_green));
    create_subTitleMenuItem(parent, "AID", display_menu_STAT_PERKS, lv_color_hex(Dark_green));


    //TODO put item list in a scrollable box
    //Draw Itemlist
    int pos = 60;
    int drop = 24;
    drawINVListItem(parent, ".44 Pistol", pos, false);
    drawINVListItem(parent, "10mm Pistol", pos+=drop, true);
    drawINVListItem(parent, "Combat Shotgun", pos+=drop, false);
    drawINVListItem(parent, "Fat Man", pos+=drop, false);
    drawINVListItem(parent, "Minigun", pos+=drop, false);
    drawINVListItem(parent, "Pipe Gun", pos+=drop, false);
    drawINVListItem(parent, "Submachine Gun", pos+=drop, false);
    drawINVListItem(parent, "Thirst Zapper", pos+=drop, false);
    //Draw Selected Item image and stats
    loadImage(parent, &INV_10mmPistol, 250, 60); //Image must be 180x120
    drop = 20;
    drawINVItemStatsInstance(parent,pos = 180,"Damage", "19");
    drawINVItemStatsInstance(parent,pos+=drop,"Fire Rate", "48");
    drawINVItemStatsInstance(parent,pos+=drop,"Range", "83");
    drawINVItemStatsInstance(parent,pos+=drop,"Accuracy", "60");
    drawINVItemStatsInstance(parent,pos+=drop,"Weight", "3.5");
    drawINVItemStatsInstance(parent,pos+=drop,"Value", "50");


    //Draw footer
    drawRect(parent,5,304,115,16,lv_color_hex(Dark_green)); //Carry Weight background
    create_FooterText(parent, "   245/400", 10, 305);
    drawRect(parent,125,304,130,16,lv_color_hex(Dark_green)); //Caps background
    create_FooterText(parent, "   1328", 130, 305);
    //XP bar frame TODO
    drawRect(parent,260,304,215,16,lv_color_hex(Dark_green)); //Equiped Weapon Stats background
    lv_obj_t *lblAP = create_FooterText(parent, "18     46", 400, 305);
    lv_obj_set_width(lblAP, 70);
    lv_obj_set_style_text_align(lblAP,LV_TEXT_ALIGN_RIGHT,0);
}

void drawDATA(lv_obj_t *parent){
    int qrsize = 250;
    // Create the QR code widget
    lv_obj_t * qr = lv_qrcode_create(parent, qrsize, lv_color_hex(Light_green), lv_color_hex(0x000000));
    //Center the qr code wideget on the display
    lv_obj_align(qr, LV_ALIGN_TOP_LEFT, (480-250)/2, 50);
    //Set the qrcode data
    const char * data = pipboyconf.QRcode_URL.c_str();
    lv_qrcode_update(qr, data, strlen(data));
}

void drawMAP(lv_obj_t *parent){
    drawtopLevelMenu(scr_Base, display_menu_MAP);

    // Draw Map
    loadImage(parent, &MAP_test, 0, 45); 
    //Size x = 480, y 45 to 300 = 255

    // Draw Footer
    drawRect(parent,5,304,115,16,lv_color_hex(Dark_green)); //Date background
    create_FooterText(parent, "10.23.2077", 10, 305);
    drawRect(parent,125,304,115,16,lv_color_hex(Dark_green)); //Time background
    create_FooterText(parent, "9:42 AM", 130, 305);
    drawRect(parent,245,304,230,16,lv_color_hex(Dark_green)); //Location background
    lv_obj_t *lblAP = create_FooterText(parent, "New Zealand", 250, 305);
    lv_obj_set_width(lblAP, 220);
    lv_obj_set_style_text_align(lblAP,LV_TEXT_ALIGN_RIGHT,0);
}

void drawRADIOChartData(lv_obj_t *chart, int raw_data[], int raw_data_size){
    // Increase total points on the chart for higher curve resolution
    uint16_t steps_per_segment = 10;
    uint16_t total_points = (raw_data_size - 1) * steps_per_segment + 1;

    lv_chart_set_point_count(chart, total_points);

    // Hide dots and round line joints 
    lv_chart_series_t * series = lv_chart_add_series(chart, lv_color_hex(Light_green), LV_CHART_AXIS_PRIMARY_Y);

    // Fill chart using Catmull-Rom spline interpolation
    for (int i = 0; i < raw_data_size - 1; i++) {
        int32_t p0 = (i == 0) ? raw_data[i] : raw_data[i - 1];
        int32_t p1 = raw_data[i];
        int32_t p2 = raw_data[i + 1];
        int32_t p3 = (i + 2 >= raw_data_size) ? raw_data[i + 1] : raw_data[i + 2];

        for (int step = 0; step < steps_per_segment; step++) {
            float t = (float)step / steps_per_segment;
            float t2 = t * t;
            float t3 = t2 * t;

            /* Catmull-Rom spline formula */
            int32_t val = 0.5f * ((2 * p1) + (-p0 + p2) * t +
                        (2 * p0 - 5 * p1 + 4 * p2 - p3) * t2 +
                        (-p0 + 3 * p1 - 3 * p2 + p3) * t3);

            lv_chart_set_next_value(chart, series, val);
        }
    }
    lv_chart_set_next_value(chart, series, raw_data[raw_data_size - 1]);
}

void drawRADIO(lv_obj_t *parent){
    drawtopLevelMenu(scr_Base, display_menu_RADIO);
    //TODO make it play music
    songList = lv_list_create(scr_Base);
    lv_obj_set_style_pad_row(songList, 5, 0);
    lv_obj_set_style_bg_color(songList, lv_color_black(), 0);
    lv_obj_set_style_border_width(songList, 0, LV_PART_MAIN);
    lv_obj_set_size(songList, 240, 240);
    lv_obj_align(songList, LV_ALIGN_TOP_LEFT, 5, 50);
    lv_obj_set_scrollbar_mode(songList, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_scroll_dir(songList, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(songList, LV_SCROLLBAR_MODE_OFF);
    
    // Create the song list
    createRADIObutton(songList, "Ain't That a Kick in the Head");
    createRADIObutton(songList, "Big Iron");
    createRADIObutton(songList, "Butcher Pete");
    createRADIObutton(songList, "Crawl Out");
    createRADIObutton(songList, "I Don't Want to Set the World on Fire");
    createRADIObutton(songList, "Jingle, Jangle, Jingle");
    createRADIObutton(songList, "Set the World");
    createRADIObutton(songList, "Uranium Fever");

    // Select the first button by default
    currentSong = lv_obj_get_child(songList, 0);
    lv_obj_add_state(currentSong, LV_STATE_CHECKED);


    // Create the sound graph
    lv_obj_t * chart = lv_chart_create(scr_Base);
    lv_chart_set_type(chart, LV_CHART_TYPE_LINE);
    lv_obj_set_size(chart, 200, 200);
    lv_obj_align(chart, LV_ALIGN_TOP_LEFT, 260, 50);
    lv_obj_set_style_bg_color(chart, lv_color_black(), 0);
    lv_obj_set_style_border_color(chart, lv_color_hex(Light_green), 0);
    lv_chart_set_div_line_count(chart, 0, 0);
    lv_obj_set_style_radius(chart, 0, 0);
    lv_obj_set_style_border_width(chart, 2, 0);
    lv_obj_set_style_border_side(chart, LV_BORDER_SIDE_BOTTOM | LV_BORDER_SIDE_RIGHT, 0);
    lv_obj_set_style_size(chart, 0, LV_PART_INDICATOR); // We dont want indicator dots
    lv_obj_set_style_line_rounded(chart, true, LV_PART_ITEMS);
    
    /*Prefill with data*/
    int raw_data[] = {45, 55, 35, 65, 45, 70, 30, 75, 20};
    drawRADIOChartData(chart, raw_data, (sizeof(raw_data) / sizeof(raw_data[0])));

    //lv_timer_create(add_data, 300, chart);

    //Draw Footer
    drawRect(parent,5,304,470,16,lv_color_hex(Dark_green)); //Blank footer background
}

void init_sdcard(){
    sdmmc_card_t *card = NULL;

    // Keep GPIO 10 (CS/DAT3) high so the card stays in SD mode
    gpio_reset_pin(GPIO_NUM_10);
    gpio_set_direction(GPIO_NUM_10, GPIO_MODE_OUTPUT);
    gpio_set_level(GPIO_NUM_10, 1);

    esp_vfs_fat_sdmmc_mount_config_t mount_config = {
        .format_if_mount_failed = false,
        .max_files = 5,
        .allocation_unit_size = 16 * 1024
    };

    sdmmc_host_t host = SDMMC_HOST_DEFAULT();
    sdmmc_slot_config_t slot_config = SDMMC_SLOT_CONFIG_DEFAULT();
    slot_config.width = 1;
    slot_config.clk = GPIO_NUM_12;
    slot_config.cmd = GPIO_NUM_11;
    slot_config.d0  = GPIO_NUM_13;
    slot_config.flags |= SDMMC_SLOT_FLAG_INTERNAL_PULLUP;

    esp_err_t ret = esp_vfs_fat_sdmmc_mount("/sdcard", &host, &slot_config, &mount_config, &card);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "SD mount failed: %s", esp_err_to_name(ret));
        return;
    }
    
    // Read & parse "/sdcard/config.json"
    ESP_LOGI(TAG,"SD card attached. Attempting to load config.");
    readConfigFromSD(MOUNT_POINT "/config.json", &pipboyconf);

    // Cleanup when finished
    esp_vfs_fat_sdcard_unmount("/sdcard", card);

}

void ui_init(void)
{
    if(debug_mode)vTaskDelay(pdMS_TO_TICKS(3000)); // Wait 3s for USB monitor to attach
    lv_disp_t *disp = lv_disp_get_default();
    lv_theme_t *theme = lv_theme_default_init(disp, lv_palette_main(LV_PALETTE_BLUE),
                                              lv_palette_main(LV_PALETTE_RED), true, LV_FONT_DEFAULT);
    lv_disp_set_theme(disp, theme);

    //Setup base screen screen
    scr_Base = lv_scr_act();
    lv_obj_set_style_bg_color(scr_Base, lv_color_black(), 0);
    lv_obj_clear_flag(scr_Base, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_pad_all(scr_Base, 0, 0);
    lv_obj_set_style_pad_gap(scr_Base, 0, 0);

    init_sdcard();

    drawSTAT(scr_Base);
}
