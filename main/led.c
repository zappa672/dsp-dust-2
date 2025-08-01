#include "led.h"

#include "esp_log.h"


#define LED_MATRIX_GPIO              17
#define LED_MATRIX_RMT_RESOLUTION_HZ 10 * 1000 * 1000 // 10MHz


static const char *TAG = "dsp-dust-2-led";


static led_strip_handle_t led_strip;


void led_configure(void) {
    led_strip_config_t strip_config = {
        .strip_gpio_num = LED_MATRIX_GPIO,
        .max_leds = LED_MATRIX_WIDTH*LED_MATRIX_HEIGHT,
    };

    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = LED_MATRIX_RMT_RESOLUTION_HZ,
        .flags.with_dma = false,
    };

    ESP_LOGI(TAG, "new rmt device");
    ESP_ERROR_CHECK(
        led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip)
    );

    led_strip_clear(led_strip);
}

void led_clear() {
    led_strip_clear(led_strip);
}

/// @brief helper to calc linear index of pixel in matrix
size_t led_pixel_index(size_t row, size_t col) {
    return col * LED_MATRIX_HEIGHT + (col % 2 ? LED_MATRIX_HEIGHT - row - 1 : row);
}

void led_draw_img(uint16_t* img, color_t* plt, double brt) {
    for (size_t row = 0; row < LED_MATRIX_HEIGHT; row++) {
        for (size_t col = 0; col < LED_MATRIX_WIDTH; col++) {
            size_t clr_idx = img[row*LED_MATRIX_HEIGHT + col];
            led_strip_set_pixel(led_strip, led_pixel_index(row, col),
                                (int)(plt[clr_idx].b * brt),
                                (int)(plt[clr_idx].g * brt),
                                (int)(plt[clr_idx].r * brt));    
        }
    }
    led_strip_refresh(led_strip);
}

void led_draw_column(size_t col, size_t col_height, color_t col_plt[LED_MATRIX_HEIGHT]) {
    if (col >= LED_MATRIX_WIDTH) {
        return;
    }

    float amp = 1.0;
    for (size_t row = 0; row < LED_MATRIX_HEIGHT; row++) {
        size_t pixel = (col * LED_MATRIX_HEIGHT) + (col % 2 ? row : LED_MATRIX_HEIGHT - row - 1);
        if (row < col_height) {
            led_strip_set_pixel(led_strip, pixel,
                                (int)(amp*col_plt[row].r),
                                (int)(amp*col_plt[row].g),
                                (int)(amp*col_plt[row].b));
        } else {
            led_strip_set_pixel(led_strip, pixel, 0, 0, 0);
        }
    }
}
