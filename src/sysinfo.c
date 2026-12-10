#include <lvgl.h>
#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/version.h>
#include <zephyr/sys/printk.h>
#include <soc.h>
#include "sysinfo.h"

static lv_obj_t *prev_scr;
static lv_obj_t *uptime_label;
static lv_timer_t *uptime_timer;

static void uptime_cb(lv_timer_t *t)
{
	int64_t s = k_uptime_get() / 1000;

	lv_label_set_text_fmt(uptime_label, "%02d:%02d:%02d",
			      (int)(s / 3600), (int)((s / 60) % 60), (int)(s % 60));
}

static void back_cb(lv_event_t *e)
{
	lv_timer_del(uptime_timer);
	uptime_timer = NULL;
	lv_scr_load_anim(prev_scr, LV_SCR_LOAD_ANIM_NONE, 0, 0, true);
}

static lv_obj_t *add_card(lv_obj_t *parent, const char *title, uint32_t accent)
{
	lv_obj_t *card = lv_obj_create(parent);

	lv_obj_remove_style_all(card);
	lv_obj_set_size(card, 366, LV_SIZE_CONTENT);
	lv_obj_set_style_bg_color(card, lv_color_hex(0x1F2937), 0);
	lv_obj_set_style_bg_opa(card, LV_OPA_COVER, 0);
	lv_obj_set_style_radius(card, 20, 0);
	lv_obj_set_style_border_width(card, 1, 0);
	lv_obj_set_style_border_color(card, lv_color_hex(0x2F3B4D), 0);
	lv_obj_set_style_pad_all(card, 18, 0);
	lv_obj_set_style_pad_row(card, 10, 0);
	lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
	lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);

	lv_obj_t *t = lv_label_create(card);

	lv_label_set_text(t, title);
	lv_obj_set_style_text_font(t, &lv_font_montserrat_20, 0);
	lv_obj_set_style_text_color(t, lv_color_hex(accent), 0);
	return card;
}

static lv_obj_t *add_row(lv_obj_t *card, const char *key, const char *val)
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
	return v;
}

static const char *rev_name(uint32_t rev)
{
	switch (rev) {
	case 0x1001: return "Z";
	case 0x1003: return "Y";
	case 0x2001: return "X";
	case 0x2003: return "V";
	default:     return "?";
	}
}

void sysinfo_open(void)
{
	char buf[48];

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

	lv_label_set_text(title, "System");
	lv_obj_set_style_text_font(title, &lv_font_montserrat_28, 0);
	lv_obj_set_style_text_color(title, lv_color_white(), 0);
	lv_obj_align(title, LV_ALIGN_TOP_LEFT, 156, 22);

	/* Software card */
	lv_obj_t *sw = add_card(scr, "Software", 0x4C8DFF);

	lv_obj_align(sw, LV_ALIGN_TOP_LEFT, 24, 84);
	add_row(sw, "Board", CONFIG_BOARD);
	add_row(sw, "Zephyr", KERNEL_VERSION_STRING);
	snprintk(buf, sizeof(buf), "%d.%d.%d", LVGL_VERSION_MAJOR,
		 LVGL_VERSION_MINOR, LVGL_VERSION_PATCH);
	add_row(sw, "LVGL", buf);
	add_row(sw, "Built", __DATE__ " " __TIME__);
	snprintk(buf, sizeof(buf), "%d KB", CONFIG_LV_Z_MEM_POOL_SIZE / 1024);
	add_row(sw, "LVGL pool", buf);
	uptime_label = add_row(sw, "Uptime", "00:00:00");

	/* Hardware card */
	lv_obj_t *hw = add_card(scr, "Hardware", 0x2ED573);

	lv_obj_align(hw, LV_ALIGN_TOP_RIGHT, -24, 84);
	add_row(hw, "MCU", "STM32H743");
	snprintk(buf, sizeof(buf), "%s", rev_name(DBGMCU->IDCODE >> 16));
	add_row(hw, "Revision", buf);
	snprintk(buf, sizeof(buf), "%u MHz",
		 (unsigned int)(sys_clock_hw_cycles_per_sec() / 1000000U));
	add_row(hw, "CPU clock", buf);
	snprintk(buf, sizeof(buf), "%u KB",
		 (unsigned int)(*(volatile uint16_t *)FLASHSIZE_BASE));
	add_row(hw, "Flash", buf);
	snprintk(buf, sizeof(buf), "%u MB MT48LC16M16A2",
		 (unsigned int)(DT_REG_SIZE(DT_NODELABEL(sdram1)) / (1024U * 1024U)));
	add_row(hw, "SDRAM", buf);
	add_row(hw, "Display", "AT070TN94 800x480");
	add_row(hw, "Touch", "XPT2046 (SPI)");
	snprintk(buf, sizeof(buf), "%08X-%08X-%08X",
		 (unsigned int)*(volatile uint32_t *)(UID_BASE + 8),
		 (unsigned int)*(volatile uint32_t *)(UID_BASE + 4),
		 (unsigned int)*(volatile uint32_t *)(UID_BASE));
	add_row(hw, "Unique ID", buf);

	uptime_cb(NULL);
	uptime_timer = lv_timer_create(uptime_cb, 1000, NULL);

	lv_scr_load(scr);
}