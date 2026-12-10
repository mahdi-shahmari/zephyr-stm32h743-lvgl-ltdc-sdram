#include <lvgl.h>
#include <zephyr/kernel.h>
#include "menu.h"
#include "sysinfo.h"
#include "icons.h"
#include "about.h"

#define CARD_W 240
#define CARD_H 170
#define GAP    20

struct menu_item {
	const char *icon;
	const char *title;
	const char *subtitle;
	uint32_t accent;
	void (*on_click)(void);
};

/* To add a new card, add one line here. */
static const struct menu_item items[] = {
	{ LV_SYMBOL_HOME,     "Dashboard", "Overview",         0x4C8DFF, NULL },
	{ LV_SYMBOL_EYE_OPEN, "Sensors",   "Live readings",    0x2ED573, NULL },
	{ LV_SYMBOL_SETTINGS, "Control",   "Outputs",          0xFFA502, NULL },
	{ LV_SYMBOL_WIFI,     "Network",   "Connectivity",     0xA55EEA, NULL },
	{ LV_SYMBOL_BELL,     "Alerts",    "Notifications",    0xFF4757, NULL },
	{ LV_SYMBOL_LIST,     "System",    "Device info",      0x1ECBE1, sysinfo_open},
    { LV_SYMBOL_IMAGE,    "Icons",     "LVGL symbols",     0xFF6B81, icons_open },
	{ LV_SYMBOL_FILE,     "About me",  "Who I am",      0xFFC048, about_open },
    { LV_SYMBOL_USB,      "USB",       "USB Device",       0xBC22FF, NULL },
    { LV_SYMBOL_BLUETOOTH,"Bluetiooth","Bluetooth Device", 0x4444FF, NULL },
    { LV_SYMBOL_DIRECTORY,"Files",     "File Manager",     0xFFFFFFF, NULL },
};

static lv_obj_t *status_label;
static lv_style_t style_card;
static lv_style_t style_card_pressed;
static lv_style_transition_dsc_t trans;
static const lv_style_prop_t trans_props[] = {
	LV_STYLE_BG_COLOR, LV_STYLE_BORDER_COLOR, 0
};

static void init_styles(void)
{
	lv_style_transition_dsc_init(&trans, trans_props, lv_anim_path_linear,
				     120, 0, NULL);

	lv_style_init(&style_card);
	lv_style_set_bg_color(&style_card, lv_color_hex(0x1F2937));
	lv_style_set_bg_opa(&style_card, LV_OPA_COVER);
	lv_style_set_radius(&style_card, 20);
	lv_style_set_border_width(&style_card, 1);
	lv_style_set_border_color(&style_card, lv_color_hex(0x2F3B4D));
	lv_style_set_shadow_width(&style_card, 18);
	lv_style_set_shadow_ofs_y(&style_card, 6);
	lv_style_set_shadow_opa(&style_card, LV_OPA_40);
	lv_style_set_shadow_color(&style_card, lv_color_black());
	lv_style_set_pad_all(&style_card, 16);
	lv_style_set_transition(&style_card, &trans);

	lv_style_init(&style_card_pressed);
	lv_style_set_bg_color(&style_card_pressed, lv_color_hex(0x2B3A52));
	lv_style_set_border_color(&style_card_pressed, lv_color_hex(0x4C8DFF));
}

static void card_event_cb(lv_event_t *e)
{
	const struct menu_item *it = lv_event_get_user_data(e);

	lv_label_set_text_fmt(status_label, "Opened: %s", it->title);
	printk("menu: %s\n", it->title);
	if (it->on_click) {
		it->on_click();
	}
}

static void create_card(lv_obj_t *parent, const struct menu_item *it)
{
	lv_obj_t *card = lv_obj_create(parent);

	lv_obj_remove_style_all(card);
	lv_obj_set_size(card, CARD_W, CARD_H);
	lv_obj_add_style(card, &style_card, 0);
	lv_obj_add_style(card, &style_card_pressed, LV_STATE_PRESSED);
	lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_add_event_cb(card, card_event_cb, LV_EVENT_CLICKED,
			    (void *)it);

	lv_obj_t *badge = lv_obj_create(card);

	lv_obj_remove_style_all(badge);
	lv_obj_clear_flag(badge, LV_OBJ_FLAG_CLICKABLE);
	lv_obj_set_size(badge, 56, 56);
	lv_obj_set_style_radius(badge, LV_RADIUS_CIRCLE, 0);
	lv_obj_set_style_bg_color(badge, lv_color_hex(it->accent), 0);
	lv_obj_set_style_bg_opa(badge, LV_OPA_30, 0);
	lv_obj_align(badge, LV_ALIGN_TOP_LEFT, 0, 0);

	lv_obj_t *icon = lv_label_create(badge);

	lv_label_set_text(icon, it->icon);
	lv_obj_set_style_text_font(icon, &lv_font_montserrat_28, 0);
	lv_obj_set_style_text_color(icon, lv_color_hex(it->accent), 0);
	lv_obj_center(icon);

	lv_obj_t *title = lv_label_create(card);

	lv_label_set_text(title, it->title);
	lv_obj_set_style_text_font(title, &lv_font_montserrat_20, 0);
	lv_obj_set_style_text_color(title, lv_color_white(), 0);
	lv_obj_align(title, LV_ALIGN_BOTTOM_LEFT, 0, -24);

	lv_obj_t *sub = lv_label_create(card);

	lv_label_set_text(sub, it->subtitle);
	lv_obj_set_style_text_font(sub, &lv_font_montserrat_14, 0);
	lv_obj_set_style_text_color(sub, lv_color_hex(0x8FA3BF), 0);
	lv_obj_align(sub, LV_ALIGN_BOTTOM_LEFT, 0, 0);
}

void menu_create(void)
{
	lv_obj_t *scr = lv_scr_act();

	init_styles();

	lv_obj_set_style_bg_color(scr, lv_color_hex(0x0B1220), 0);
	lv_obj_set_style_bg_grad_color(scr, lv_color_hex(0x16213A), 0);
	lv_obj_set_style_bg_grad_dir(scr, LV_GRAD_DIR_VER, 0);

	/* Header */
	lv_obj_t *title = lv_label_create(scr);

	lv_label_set_text(title, "Control Center");
	lv_obj_set_style_text_font(title, &lv_font_montserrat_28, 0);
	lv_obj_set_style_text_color(title, lv_color_white(), 0);
	lv_obj_align(title, LV_ALIGN_TOP_LEFT, 24, 14);

	status_label = lv_label_create(scr);
	lv_label_set_text(status_label, "Select an option");
	lv_obj_set_style_text_font(status_label, &lv_font_montserrat_14, 0);
	lv_obj_set_style_text_color(status_label, lv_color_hex(0x8FA3BF), 0);
	lv_obj_align(status_label, LV_ALIGN_TOP_LEFT, 26, 52);

	/* Card grid: wraps and scrolls if more cards are added */
	lv_obj_t *grid = lv_obj_create(scr);

	lv_obj_remove_style_all(grid);
	lv_obj_set_size(grid, 3 * CARD_W + 2 * GAP, 480 - 92);
	lv_obj_align(grid, LV_ALIGN_TOP_MID, 0, 84);
	lv_obj_set_flex_flow(grid, LV_FLEX_FLOW_ROW_WRAP);
	lv_obj_set_style_pad_row(grid, GAP, 0);
	lv_obj_set_style_pad_column(grid, GAP, 0);
	lv_obj_set_scroll_dir(grid, LV_DIR_VER);

	for (size_t i = 0; i < ARRAY_SIZE(items); i++) {
		create_card(grid, &items[i]);
	}
}