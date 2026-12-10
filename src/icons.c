#include <lvgl.h>
#include "icons.h"

#define SYM(n) { LV_SYMBOL_##n, #n }

static const struct {
	const char *sym;
	const char *name;
} syms[] = {
	SYM(AUDIO), SYM(VIDEO), SYM(LIST), SYM(OK), SYM(CLOSE), SYM(POWER),
	SYM(SETTINGS), SYM(HOME), SYM(DOWNLOAD), SYM(DRIVE), SYM(REFRESH),
	SYM(MUTE), SYM(VOLUME_MID), SYM(VOLUME_MAX), SYM(IMAGE), SYM(TINT),
	SYM(PREV), SYM(PLAY), SYM(PAUSE), SYM(STOP), SYM(NEXT), SYM(EJECT),
	SYM(LEFT), SYM(RIGHT), SYM(PLUS), SYM(MINUS), SYM(EYE_OPEN),
	SYM(EYE_CLOSE), SYM(WARNING), SYM(SHUFFLE), SYM(UP), SYM(DOWN),
	SYM(LOOP), SYM(DIRECTORY), SYM(UPLOAD), SYM(CALL), SYM(CUT),
	SYM(COPY), SYM(SAVE), SYM(BARS), SYM(ENVELOPE), SYM(CHARGE),
	SYM(PASTE), SYM(BELL), SYM(KEYBOARD), SYM(GPS), SYM(FILE),
	SYM(WIFI), SYM(BATTERY_FULL), SYM(BATTERY_3), SYM(BATTERY_2),
	SYM(BATTERY_1), SYM(BATTERY_EMPTY), SYM(USB), SYM(BLUETOOTH),
	SYM(TRASH), SYM(EDIT), SYM(BACKSPACE), SYM(SD_CARD), SYM(NEW_LINE),
};

static lv_obj_t *prev_scr;

static void back_cb(lv_event_t *e)
{
	lv_scr_load_anim(prev_scr, LV_SCR_LOAD_ANIM_NONE, 0, 0, true);
}

void icons_open(void)
{
	size_t i = 0;
	prev_scr = lv_scr_act();

	lv_obj_t *scr = lv_obj_create(NULL);

	lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_set_style_bg_color(scr, lv_color_hex(0x0B1220), 0);

	lv_obj_t *back = lv_btn_create(scr);

	lv_obj_set_size(back, 110, 48);
	lv_obj_align(back, LV_ALIGN_TOP_LEFT, 24, 16);
	lv_obj_set_style_radius(back, 14, 0);
	lv_obj_set_style_bg_color(back, lv_color_hex(0x2B3A52), 0);
	lv_obj_add_event_cb(back, back_cb, LV_EVENT_CLICKED, NULL);

	lv_obj_t *bl = lv_label_create(back);

	lv_label_set_text(bl, LV_SYMBOL_LEFT " Back");
	lv_obj_center(bl);

	lv_obj_t *title = lv_label_create(scr);

	lv_label_set_text(title, "LVGL Symbols");
	lv_obj_set_style_text_font(title, &lv_font_montserrat_28, 0);
	lv_obj_set_style_text_color(title, lv_color_white(), 0);
	lv_obj_align(title, LV_ALIGN_TOP_LEFT, 156, 22);

	lv_obj_t *grid = lv_obj_create(scr);

	lv_obj_remove_style_all(grid);
	lv_obj_set_size(grid, 780, 480 - 84);
	lv_obj_align(grid, LV_ALIGN_TOP_MID, 0, 80);
	lv_obj_set_flex_flow(grid, LV_FLEX_FLOW_ROW_WRAP);
	lv_obj_set_style_pad_row(grid, 8, 0);
	lv_obj_set_style_pad_column(grid, 8, 0);
	lv_obj_set_scroll_dir(grid, LV_DIR_VER);

	for (i = 0; i < 60; i++) {
		lv_obj_t *c = lv_obj_create(grid);

		lv_obj_remove_style_all(c);
		lv_obj_clear_flag(c, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
		lv_obj_set_size(c, 120, 78);
		lv_obj_set_style_bg_color(c, lv_color_hex(0x1F2937), 0);
		lv_obj_set_style_bg_opa(c, LV_OPA_COVER, 0);
		lv_obj_set_style_radius(c, 12, 0);

		lv_obj_t *s = lv_label_create(c);

		lv_label_set_text(s, syms[i].sym);
		lv_obj_set_style_text_font(s, &lv_font_montserrat_28, 0);
		lv_obj_set_style_text_color(s, lv_color_white(), 0);
		lv_obj_align(s, LV_ALIGN_TOP_MID, 0, 8);

		lv_obj_t *n = lv_label_create(c);

		lv_label_set_text(n, syms[i].name);
		lv_obj_set_style_text_color(n, lv_color_hex(0x8FA3BF), 0);
		lv_obj_align(n, LV_ALIGN_BOTTOM_MID, 0, -6);
	}

	lv_scr_load(scr);
}