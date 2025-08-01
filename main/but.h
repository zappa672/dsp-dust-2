#pragma once

#include "led_strip.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum button {
    BUTTON_0 = 0,
    BUTTON_1 = 1,
    BUTTON_2 = 2,
    BUTTON_3 = 3,
    BUTTON_4 = 4,
    BUTTON_COUNT = 5,
} button_t;

typedef void (*button_cb_fn)(button_t but);

void but_configure(void);

void but_check(button_cb_fn but_cb);

#ifdef __cplusplus
}
#endif
