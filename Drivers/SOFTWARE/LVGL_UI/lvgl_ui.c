#include "./SOFTWARE/LVGL_UI/lvgl_ui.h"
#include "./SOFTWARE/OPEN/open.h"
#include "./BSP/MOTOR/motor.h"
#include "./BSP/BEEP/beep.h"
#include "./BSP/as608/as608.h"
#include "./SYSTEM/delay/delay.h"
#include "string.h"
#include "stdio.h"

/* ---- 颜色定义 ---- */
#define UI_COLOR_BG       lv_color_hex(0xF0F4F8)
#define UI_COLOR_PANEL    lv_color_hex(0xFFFFFF)
#define UI_COLOR_BTN      lv_color_hex(0xBBDEFB)
#define UI_COLOR_BTN_PR   lv_color_hex(0x1565C0)
#define UI_COLOR_OK       lv_color_hex(0x4CAF50)
#define UI_COLOR_DEL      lv_color_hex(0xEF5350)
#define UI_COLOR_TEXT     lv_color_hex(0x1E293B)
#define UI_COLOR_ACCENT   lv_color_hex(0x0284C7)

/* ---- 控件句柄 ---- */
static lv_obj_t *lbl_time;
static lv_obj_t *lbl_status;
static lv_obj_t *lbl_password;
static lv_obj_t *btnm_keypad;
static lv_obj_t *btn_lock;
static lv_obj_t *lbl_lock_text;

/* ---- 密码显示缓冲 ---- */
static char pw_display[20] = "_  _  _  _  _  _";
static uint8_t pw_chars[6] = {0};

/* ---- 延迟动作标志: 0=无, 1=enroll, 2=verify ---- */
static volatile uint8_t pending_action = 0;

/* ---- 状态恢复定时器 ---- */
static lv_timer_t *status_timer = NULL;

static void status_timer_cb(lv_timer_t *t)
{
    (void)t;
    lv_label_set_text(lbl_status, "Enter Password");
    lv_obj_set_style_text_color(lbl_status, UI_COLOR_ACCENT, 0);
    lv_obj_align(lbl_status, LV_ALIGN_TOP_MID, 0, 50);
    status_timer = NULL;
}

/* ---- 按钮矩阵映射 ---- */
static const char *btnm_map[] = {
    "1", "2", "3", "\n",
    "4", "5", "6", "\n",
    "7", "8", "9", "\n",
    "DEL", "0", "OK", "\n",
    "Show", "Set", "\n",
    "Enroll", "Finger", ""
};
 
/* ---- 样式 ---- */
static lv_style_t style_bg;
static lv_style_t style_btnm_bg;
static lv_style_t style_btnm_items;

/* ---- 前向声明 ---- */
static void btnm_event_cb(lv_event_t *e);
static void lock_btn_event_cb(lv_event_t *e);
static void update_pw_display(void);

void lvgl_ui_init(void)
{
    /* 初始化样式 */
    lv_style_init(&style_bg);
    lv_style_set_bg_color(&style_bg, UI_COLOR_BG);

    lv_style_init(&style_btnm_bg);
    lv_style_set_bg_color(&style_btnm_bg, UI_COLOR_PANEL);
    lv_style_set_border_width(&style_btnm_bg, 0);
    lv_style_set_pad_all(&style_btnm_bg, 8);
    lv_style_set_pad_gap(&style_btnm_bg, 6);
    lv_style_set_radius(&style_btnm_bg, 12);

    lv_style_init(&style_btnm_items);
    lv_style_set_bg_color(&style_btnm_items, UI_COLOR_BTN);
    lv_style_set_text_color(&style_btnm_items, UI_COLOR_TEXT);
    lv_style_set_radius(&style_btnm_items, 8);
    lv_style_set_border_width(&style_btnm_items, 0);

    /* 设置屏幕背景 */
    lv_obj_add_style(lv_scr_act(), &style_bg, 0);

    /* 时间标签 */
    lbl_time = lv_label_create(lv_scr_act());
    lv_obj_set_pos(lbl_time, 20, 10);
    lv_obj_set_style_text_color(lbl_time, UI_COLOR_TEXT, 0);
    lv_obj_set_style_text_font(lbl_time, &lv_font_montserrat_16, 0);
    lv_label_set_text(lbl_time, "00:00:00");

    /* 状态标签 */
    lbl_status = lv_label_create(lv_scr_act());
    lv_obj_set_style_text_color(lbl_status, UI_COLOR_ACCENT, 0);
    lv_obj_set_style_text_font(lbl_status, &lv_font_montserrat_20, 0);
    lv_label_set_text(lbl_status, "Enter Password");
    lv_obj_align(lbl_status, LV_ALIGN_TOP_MID, 0, 50);

    /* 密码显示标签 */
    lbl_password = lv_label_create(lv_scr_act());
    lv_obj_set_style_text_color(lbl_password, UI_COLOR_TEXT, 0);
    lv_obj_set_style_text_font(lbl_password, &lv_font_montserrat_24, 0);
    lv_label_set_text(lbl_password, pw_display);
    lv_obj_align(lbl_password, LV_ALIGN_TOP_MID, 0, 120);

    /* 按钮矩阵 */
    btnm_keypad = lv_btnmatrix_create(lv_scr_act());
    lv_btnmatrix_set_map(btnm_keypad, btnm_map);
    lv_obj_set_size(btnm_keypad, 440, 580);
    lv_obj_align(btnm_keypad, LV_ALIGN_TOP_MID, 0, 180);
    lv_obj_add_style(btnm_keypad, &style_btnm_bg, 0);
    lv_obj_add_style(btnm_keypad, &style_btnm_items, LV_PART_ITEMS);
    lv_obj_add_event_cb(btnm_keypad, btnm_event_cb, LV_EVENT_PRESSED, NULL);

    /* 锁门按钮（初始隐藏） */
    btn_lock = lv_btn_create(lv_scr_act());
    lv_obj_set_size(btn_lock, 200, 60);
    lv_obj_align(btn_lock, LV_ALIGN_CENTER, 0, 40);
    lv_obj_set_style_bg_color(btn_lock, UI_COLOR_OK, 0);
    lv_obj_set_style_radius(btn_lock, 12, 0);
    lv_obj_add_event_cb(btn_lock, lock_btn_event_cb, LV_EVENT_CLICKED, NULL);
    lbl_lock_text = lv_label_create(btn_lock);
    lv_label_set_text(lbl_lock_text, "Lock Door");
    lv_obj_center(lbl_lock_text);
    lv_obj_add_flag(btn_lock, LV_OBJ_FLAG_HIDDEN);
}

/* ---- 公开API实现 ---- */

void lvgl_ui_set_status(const char *msg)
{
    lv_label_set_text(lbl_status, msg);
    lv_obj_set_style_text_color(lbl_status, UI_COLOR_ACCENT, 0);
    lv_obj_align(lbl_status, LV_ALIGN_TOP_MID, 0, 50);
}

void lvgl_ui_set_status_temp(const char *msg, uint32_t ms)
{
    lv_label_set_text(lbl_status, msg);
    lv_obj_set_style_text_color(lbl_status, lv_color_hex(0xEF5350), 0);
    lv_obj_align(lbl_status, LV_ALIGN_TOP_MID, 0, 50);
    if (status_timer) lv_timer_del(status_timer);
    status_timer = lv_timer_create(status_timer_cb, ms, NULL);
    lv_timer_set_repeat_count(status_timer, 1);
}

void lvgl_ui_set_password_digit(uint8_t pos, char c)
{
    if (pos >= 6) return;
    pw_chars[pos] = c;
    update_pw_display();
}

void lvgl_ui_clear_password(void)
{
    memset(pw_chars, 0, 6);
    update_pw_display();
}

void lvgl_ui_show_door_opened(void)
{
    lv_obj_add_flag(lbl_password, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(btnm_keypad, LV_OBJ_FLAG_HIDDEN);
    lvgl_ui_set_status("Door Opened");
    lv_obj_clear_flag(btn_lock, LV_OBJ_FLAG_HIDDEN);
}

void lvgl_ui_show_main(void)
{
    lv_obj_add_flag(btn_lock, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(lbl_password, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(btnm_keypad, LV_OBJ_FLAG_HIDDEN);
    lvgl_ui_clear_password();
    lvgl_ui_set_status("Enter Password");
}

void lvgl_ui_set_time(const char *time_str)
{
    lv_label_set_text(lbl_time, time_str);
}

uint8_t lvgl_ui_get_pending_action(void)
{
    uint8_t act = pending_action;
    pending_action = 0;
    return act;
}

/* ---- 私有函数 ---- */

static void update_pw_display(void)
{
    char buf[20] = {0};
    for (uint8_t i = 0; i < 6; i++)
    {
        buf[i * 3] = pw_chars[i] ? pw_chars[i] : '_';
        if (i < 5) { buf[i*3+1] = ' '; buf[i*3+2] = ' '; }
    }
    lv_label_set_text(lbl_password, buf);
    lv_obj_align(lbl_password, LV_ALIGN_TOP_MID, 0, 120);
}

static uint8_t map_btn_to_key(const char *txt)
{
    if (strlen(txt) == 1 && txt[0] >= '1' && txt[0] <= '9')
        return txt[0] - '0';
    if (strcmp(txt, "DEL") == 0) return 10;
    if (strcmp(txt, "0") == 0) return 11;
    if (strcmp(txt, "OK") == 0) return 12;
    if (strcmp(txt, "Show") == 0) return 13;
    if (strcmp(txt, "Set") == 0) return 14;
    if (strcmp(txt, "Enroll") == 0) return 15;
    if (strcmp(txt, "Finger") == 0) return 16;
    return 0;
}

static void btnm_event_cb(lv_event_t *e)
{
    lv_obj_t *obj = lv_event_get_target(e);
    uint32_t id = lv_btnmatrix_get_selected_btn(obj);
    if (id == LV_BTNMATRIX_BTN_NONE) return;
    const char *txt = lv_btnmatrix_get_btn_text(obj, id);
    if (txt == NULL) return;

    uint8_t key = map_btn_to_key(txt);
    if (key == 15)
        pending_action = 1;
    else if (key == 16)
        pending_action = 2;
    else
        key_pres_judge(key);
}

static void lock_btn_event_cb(lv_event_t *e)
{
    (void)e;
    clear_and_main();
}
