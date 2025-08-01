#pragma once

#include "led_strip.h"

#include "clr.h"


#ifdef __cplusplus
extern "C" {
#endif

#define LED_MATRIX_WIDTH  16
#define LED_MATRIX_HEIGHT 16

/// @brief Init LED matrix
void led_configure(void);

/// @brief Turn off all LEDs on matrix
void led_clear(void);

/// @brief Display image on LED matrix
/// @param img raw pixel color indices to draw
/// @param plt pallete - mapping from color indices to RGB colors
/// @param brt britgness from 0.0 to 1.0
void led_draw_img(uint16_t* img, color_t* plt, double brt);

/// @brief 
/// @param col 
/// @param col_height 
/// @param col_plt 
void led_draw_column(size_t col, size_t col_height, color_t col_plt[LED_MATRIX_HEIGHT]);

#ifdef __cplusplus
}
#endif
