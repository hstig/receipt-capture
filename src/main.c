/*
 * Milestone 0: toolchain and display test.
 *
 * Draws eight color bars with a white frame, then blinks LD1 and logs a
 * heartbeat once per second.
 *
 * SPDX-License-Identifier: MIT
 */

#include <errno.h>

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/display.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(app, LOG_LEVEL_INF);

#define DISPLAY_NODE DT_CHOSEN(zephyr_display)
#define WIDTH        DT_PROP(DISPLAY_NODE, width)
#define HEIGHT       DT_PROP(DISPLAY_NODE, height)
#define FRAME        4 /* white border in pixels */

static const struct device *const display = DEVICE_DT_GET(DISPLAY_NODE);
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

static uint16_t line[WIDTH];

/* RGB565: white, yellow, cyan, green, magenta, red, blue, black */
static const uint16_t bars[] = {
	0xFFFF, 0xFFE0, 0x07FF, 0x07E0, 0xF81F, 0xF800, 0x001F, 0x0000,
};

static int draw_test_pattern(void)
{
	const struct display_buffer_descriptor desc = {
		.buf_size = sizeof(line),
		.width = WIDTH,
		.height = 1,
		.pitch = WIDTH,
	};
	struct display_capabilities caps;

	display_get_capabilities(display, &caps);
	LOG_INF("Display %ux%u, pixel format 0x%x", caps.x_resolution,
		caps.y_resolution, caps.current_pixel_format);

	if (caps.current_pixel_format != PIXEL_FORMAT_RGB_565) {
		LOG_ERR("Expected RGB565");
		return -ENOTSUP;
	}

	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			bool border = x < FRAME || x >= WIDTH - FRAME ||
				      y < FRAME || y >= HEIGHT - FRAME;

			line[x] = border ? 0xFFFF : bars[x * ARRAY_SIZE(bars) / WIDTH];
		}

		int ret = display_write(display, 0, y, &desc, line);

		if (ret < 0) {
			return ret;
		}
	}

	/* Not every driver needs or implements blanking control. */
	int ret = display_blanking_off(display);

	return ret == -ENOSYS ? 0 : ret;
}

int main(void)
{
	LOG_INF("receipt-capture, milestone 0");

	if (!device_is_ready(display) || !gpio_is_ready_dt(&led)) {
		LOG_ERR("Display or LED not ready");
		return 0;
	}

	int ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);

	if (ret < 0) {
		LOG_ERR("LED setup failed: %d", ret);
		return 0;
	}

	ret = draw_test_pattern();
	if (ret < 0) {
		LOG_ERR("Display test failed: %d", ret);
		return 0;
	}
	LOG_INF("Test pattern drawn");

	for (uint32_t beat = 0;; beat++) {
		gpio_pin_toggle_dt(&led);
		LOG_INF("alive %u", beat);
		k_sleep(K_SECONDS(1));
	}

	return 0;
}
