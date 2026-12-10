#include <string.h>
#include <lvgl.h>
#include "about.h"

/* TODO: replace with your real details */
#define EMAIL_TEXT    "mehdi.shahmari@gmail.com"
#define GITHUB_TEXT   "github.com/mahdi-shahmari"
#define LINKEDIN_TEXT "linkedin.com/in/mahdi-shahmari"
#define GITHUB_URL    "https://github.com/mahdi-shahmari"
#define LINKEDIN_URL  "http://www.linkedin.com/in/mahdi-shahmari"

static lv_obj_t *prev_scr;

static void back_cb(lv_event_t *e)
{
	lv_scr_load_anim(prev_scr, LV_SCR_LOAD_ANIM_NONE, 0, 0, true);
}

static lv_obj_t *card_create(lv_obj_t *parent, lv_coord_t w)
{
	lv_obj_t *c = lv_obj_create(parent);

	lv_obj_remove_style_all(c);
	lv_obj_clear_flag(c, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
	lv_obj_set_size(c, w, LV_SIZE_CONTENT);
	lv_obj_set_style_bg_color(c, lv_color_hex(0x1F2937), 0);
	lv_obj_set_style_bg_opa(c, LV_OPA_COVER, 0);
	lv_obj_set_style_radius(c, 20, 0);
	lv_obj_set_style_border_width(c, 1, 0);
	lv_obj_set_style_border_color(c, lv_color_hex(0x2F3B4D), 0);
	lv_obj_set_style_pad_all(c, 18, 0);
	lv_obj_set_style_pad_row(c, 8, 0);
	lv_obj_set_flex_flow(c, LV_FLEX_FLOW_COLUMN);
	return c;
}

static lv_obj_t *text(lv_obj_t *parent, const char *s, const lv_font_t *font,
		      uint32_t color)
{
	lv_obj_t *l = lv_label_create(parent);

	lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
	lv_obj_set_width(l, lv_pct(100));
	lv_label_set_text(l, s);
	lv_obj_set_style_text_font(l, font, 0);
	lv_obj_set_style_text_color(l, lv_color_hex(color), 0);
	return l;
}

static void add_row(lv_obj_t *card, const char *key, const char *val)
{
	lv_obj_t *row = lv_obj_create(card);

	lv_obj_remove_style_all(row);
	lv_obj_clear_flag(row, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_set_width(row, lv_pct(100));
	lv_obj_set_height(row, LV_SIZE_CONTENT);
	lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
	lv_obj_set_flex_align(row, LV_FLEX_ALIGN_SPACE_BETWEEN,
			      LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	lv_obj_t *k = lv_label_create(row);

	lv_label_set_text(k, key);
	lv_obj_set_style_text_color(k, lv_color_hex(0x8FA3BF), 0);

	lv_obj_t *v = lv_label_create(row);

	lv_label_set_text(v, val);
	lv_obj_set_style_text_color(v, lv_color_white(), 0);
}

static void add_qr(lv_obj_t *parent, const char *caption, const char *url)
{
	lv_obj_t *col = lv_obj_create(parent);

	lv_obj_remove_style_all(col);
	lv_obj_clear_flag(col, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_set_size(col, 142, LV_SIZE_CONTENT);
	lv_obj_set_flex_flow(col, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(col, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
			      LV_FLEX_ALIGN_CENTER);
	lv_obj_set_style_pad_row(col, 8, 0);

	lv_obj_t *qr = lv_qrcode_create(col, 130, lv_color_black(),
					lv_color_white());

	lv_qrcode_update(qr, url, strlen(url));
	lv_obj_set_style_border_color(qr, lv_color_white(), 0);
	lv_obj_set_style_border_width(qr, 6, 0);

	lv_obj_t *cap = lv_label_create(col);

	lv_label_set_text(cap, caption);
	lv_obj_set_style_text_color(cap, lv_color_hex(0x8FA3BF), 0);
}

void about_open(void)
{
	prev_scr = lv_scr_act();

	lv_obj_t *scr = lv_obj_create(NULL);

	lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_set_style_bg_color(scr, lv_color_hex(0x0B1220), 0);
	lv_obj_set_style_bg_grad_color(scr, lv_color_hex(0x16213A), 0);
	lv_obj_set_style_bg_grad_dir(scr, LV_GRAD_DIR_VER, 0);

	/* Back button and title */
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

	lv_label_set_text(title, "About me");
	lv_obj_set_style_text_font(title, &lv_font_montserrat_28, 0);
	lv_obj_set_style_text_color(title, lv_color_white(), 0);
	lv_obj_align(title, LV_ALIGN_TOP_LEFT, 156, 22);

	/* Left card: who I am */
	lv_obj_t *left = card_create(scr, 436);

	lv_obj_align(left, LV_ALIGN_TOP_LEFT, 24, 84);
	text(left, "Mahdi Shahmari", &lv_font_montserrat_28, 0xFFFFFF);
	text(left, "Embedded Systems Engineer | IoT | Tech Lead |"
        " Senior Android Engineer Kotlin & Jetpack | 11+ years | Based in Turkey",
	     &lv_font_montserrat_14, 0x4C8DFF);
	text(left,
	     "I build reliable software across two worlds: Android apps "
	     "(Kotlin, Jetpack Compose, Clean Architecture) and embedded "
	     "firmware (STM32, ARM Cortex-M, RTOS, LVGL). This demo runs "
	     "Zephyr RTOS and LVGL on an STM32H743 with an SDRAM framebuffer "
	     "and a polled touch panel.",
	     &lv_font_montserrat_14, 0xD6DEEB);
	text(left, "Open to remote B2B contract work with international companies.",
	     &lv_font_montserrat_14, 0x2ED573);
	add_row(left, "Email", EMAIL_TEXT);
	add_row(left, "GitHub", GITHUB_TEXT);
	add_row(left, "LinkedIn", LINKEDIN_TEXT);

	/* Right card: QR codes */
	lv_obj_t *right = card_create(scr, 320);

	lv_obj_align(right, LV_ALIGN_TOP_RIGHT, -10, 84);
	lv_obj_set_style_pad_all(right, 10, 0);
	text(right, "Scan me", &lv_font_montserrat_20, 0xFFFFFF);

	lv_obj_t *qrs = lv_obj_create(right);

	lv_obj_remove_style_all(qrs);
	lv_obj_clear_flag(qrs, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_set_width(qrs, lv_pct(100));
	lv_obj_set_height(qrs, LV_SIZE_CONTENT);
	lv_obj_set_flex_flow(qrs, LV_FLEX_FLOW_ROW);
	lv_obj_set_style_pad_column(qrs, 12, 0);
	add_qr(qrs, "GitHub", GITHUB_URL);
	add_qr(qrs, "LinkedIn", LINKEDIN_URL);

	lv_scr_load(scr);
}