#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/display.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/spi.h>
#include <lvgl.h>
#include "menu.h"
#include "sysinfo.h"
#include "icons.h"
#include <soc.h>

/* Calibration from the corner readings (as seen on the rotated screen) */
#define A_MIN 145
#define A_MAX 3805
#define B_MIN 355
#define B_MAX 3598
#define Z_THRESHOLD 250

/* 1: LVGL flips the touch for the rotated display. If touches land on the
 * opposite side of the screen, change this to 0. */
#define TOUCH_LVGL_ROTATES 1

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

static const struct spi_dt_spec xpt = SPI_DT_SPEC_GET(DT_NODELABEL(xpt2046),
	SPI_OP_MODE_MASTER | SPI_TRANSFER_MSB | SPI_WORD_SET(8), 0);

static lv_indev_drv_t indev_drv;

static int xpt_read(uint8_t cmd)
{
	uint8_t tx[3] = { cmd, 0, 0 };
	uint8_t rx[3] = { 0, 0, 0 };
	const struct spi_buf txb = { .buf = tx, .len = sizeof(tx) };
	const struct spi_buf rxb = { .buf = rx, .len = sizeof(rx) };
	const struct spi_buf_set txs = { .buffers = &txb, .count = 1 };
	const struct spi_buf_set rxs = { .buffers = &rxb, .count = 1 };

	if (spi_transceive_dt(&xpt, &txs, &rxs) < 0) {
		return -1;
	}
	return ((rx[1] << 5) | (rx[2] >> 3)) & 0x0FFF;
}

static bool xpt_touched(int *a, int *b)
{
	int z1 = xpt_read(0xB1);
	int z2 = xpt_read(0xC1);

	if (z1 < 0 || z2 < 0 || (z1 + 4095 - z2) < Z_THRESHOLD) {
		xpt_read(0x90);   /* power down */
		return false;
	}

	int sa = 0, sb = 0;

	for (int i = 0; i < 3; i++) {
		sa += xpt_read(0x91);
		sb += xpt_read(0xD1);
	}
	xpt_read(0x90);           /* power down */
	*a = sa / 3;
	*b = sb / 3;
	return true;
}

static int scale(int v, int lo, int hi, int size)
{
	long r = ((long)(v - lo) * (size - 1)) / (hi - lo);

	if (r < 0) {
		r = 0;
	}
	if (r > size - 1) {
		r = size - 1;
	}
	return (int)r;
}

static void touch_read_cb(lv_indev_drv_t *drv, lv_indev_data_t *data)
{
	static bool pressed;
	static int miss;
	static lv_coord_t x, y;
    int a, b;
	if (xpt_touched(&a, &b)) {
		/* position as seen on the screen after rotation */
		int xs = 799 - scale(a, A_MIN, A_MAX, 800);
		int ys = scale(b, B_MIN, B_MAX, 480);

		miss = 0;
		if (!pressed) {
			printk("touch seen x=%d y=%d\n", xs, ys);
		}
		pressed = true;
#if TOUCH_LVGL_ROTATES
		x = 799 - xs;
		y = 479 - ys;
#else
		x = xs;
		y = ys;
#endif
	} else if (pressed && ++miss >= 2) {
		pressed = false;
	}

	data->point.x = x;
	data->point.y = y;
	data->state = pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

int main(void)
{
	const struct device *disp = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
	int n = 0;

	if (!device_is_ready(disp)) {
		printk("display not ready\n");
		return 0;
	}
	if (!spi_is_ready_dt(&xpt)) {
		printk("touch spi not ready\n");
	}
	if (gpio_is_ready_dt(&led)) {
		gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
	}

	/* rotate the picture 180 degrees in software */
	lv_disp_t *d = lv_disp_get_default();

	d->driver->sw_rotate = 1;
	d->driver->rotated = LV_DISP_ROT_180;
	lv_disp_drv_update(d, d->driver);

	lv_indev_drv_init(&indev_drv);
	indev_drv.type = LV_INDEV_TYPE_POINTER;
	indev_drv.read_cb = touch_read_cb;
	lv_indev_drv_register(&indev_drv);

	menu_create();
	lv_task_handler();
	display_blanking_off(disp);

	while (1) {
		lv_task_handler();
		if (++n >= 100) {
			n = 0;
			gpio_pin_toggle_dt(&led);
		}
		k_sleep(K_MSEC(10));
	}
}