// !!! DO NOT ADD #pragma once !!! //

RGB_MATRIX_EFFECT(REACTIVE_FADE_DUAL)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

extern bool     g_key_pressed_state[];
extern uint32_t g_key_release_time[];
extern uint8_t  g_reactive_fade_bg_h;
extern uint8_t  g_reactive_fade_bg_s;
extern uint8_t  g_reactive_fade_fg_h;
extern uint8_t  g_reactive_fade_fg_s;
extern uint16_t g_reactive_fade_duration;

static bool REACTIVE_FADE_DUAL(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    uint8_t val = rgb_matrix_config.hsv.v;

    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();

        if (g_key_pressed_state[i]) {
            hsv_t hsv = {g_reactive_fade_fg_h, g_reactive_fade_fg_s, val};
            rgb_t rgb = hsv_to_rgb(hsv);
            rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
        } else {
            uint32_t elapsed = timer_elapsed32(g_key_release_time[i]);

            if (elapsed >= g_reactive_fade_duration) {
                hsv_t hsv = {g_reactive_fade_bg_h, g_reactive_fade_bg_s, val};
                rgb_t rgb = hsv_to_rgb(hsv);
                rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
            } else {
                uint8_t progress = (uint8_t)((elapsed * 255) / g_reactive_fade_duration);

                int16_t h_diff = (int16_t)g_reactive_fade_bg_h - (int16_t)g_reactive_fade_fg_h;
                if (h_diff > 127) h_diff -= 256;
                if (h_diff < -128) h_diff += 256;
                uint8_t h = g_reactive_fade_fg_h + (int16_t)(h_diff * progress) / 255;

                int16_t s_diff = (int16_t)g_reactive_fade_bg_s - (int16_t)g_reactive_fade_fg_s;
                uint8_t s = g_reactive_fade_fg_s + (int16_t)(s_diff * progress) / 255;

                hsv_t hsv = {h, s, val};
                rgb_t rgb = hsv_to_rgb(hsv);
                rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
            }
        }
    }

    return rgb_matrix_check_finished_leds(led_max);
}

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
