#include <math.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"

#include "but.h"
#include "clr.h"
#include "img.h"
#include "led.h"
#include "pot.h"

#define FRAME_RATE_MS 100


static const char *TAG = "dsp-dust-2";


typedef enum sys_state {
    STATE_SPECTRUM = BUTTON_0,
    STATE_HAPPY = BUTTON_1,
    STATE_ANGRY = BUTTON_2,
    STATE_CRY = BUTTON_3,
    STATE_LOVE = BUTTON_4,
} sys_state_t;


struct context {
    sys_state_t state;
    double gain;
    double bright;
    bool need_update;
} ctx;


void on_button_pressed(button_t b) {
    ctx.state = (sys_state_t) b;
    ctx.need_update = true;
}

static const double kMinDiff = 0.005;

void update_if_changed(double src, double* dst) {
    if (fabs(src - *dst) > kMinDiff) {
        *dst = src;
        ctx.need_update = true;
    }
}

void app_main(void)
{
    but_configure();
    led_configure();
    pot_configure();

    ctx.need_update = true;
    ctx.bright = -2 * kMinDiff;
    ctx.gain = -2 * kMinDiff;

    while (1) {
        update_if_changed(pot_bright(), &ctx.bright);
        update_if_changed(pot_gain(), &ctx.gain);

        but_check(on_button_pressed);

        switch (ctx.state) {
            case STATE_SPECTRUM:
                led_clear();
                break;
            case STATE_HAPPY:
                led_draw_img(kImageHappy, kImagesPalette, ctx.bright);
                break;
            case STATE_ANGRY:
                led_draw_img(kImageAngry, kImagesPalette, ctx.bright);
                break;
            case STATE_CRY:
                led_draw_img(kImageCry, kImagesPalette, ctx.bright);
                break;
            case STATE_LOVE:
                led_draw_img(kImageLove, kImagesPalette, ctx.bright);
                break;
        }

        vTaskDelay(pdMS_TO_TICKS(FRAME_RATE_MS));
    }
}
