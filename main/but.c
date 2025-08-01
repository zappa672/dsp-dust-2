#include "but.h"

#include "driver/gpio.h"

#include "esp_log.h"


static const char *TAG = "dsp-dust-2-but";

static const int button_gpio[BUTTON_COUNT] = { 18, 5, 16, 4, 15 };
static int button_state[BUTTON_COUNT] = { 1, 1, 1, 1, 1 };


void but_configure(void) {
    for (int i = 0; i < BUTTON_COUNT; i++) {
        ESP_LOGI(TAG, "gpio_input_enable(%d)", button_gpio[i]);
        ESP_ERROR_CHECK(gpio_input_enable(button_gpio[i]));
    }
}

void but_check(button_cb_fn but_cb) {
    for (int i = 0; i < BUTTON_COUNT; i++) {
        int state = gpio_get_level(button_gpio[i]);

        if (!state && button_state[i]) {
            ESP_LOGI(TAG, "Button %d pressed", i);
            but_cb((button_t)i);
        }

        button_state[i] = state;
    }
}
