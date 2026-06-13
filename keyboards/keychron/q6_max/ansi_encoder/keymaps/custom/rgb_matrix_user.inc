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

extern uint8_t  g_knob_wave_direction;
extern uint32_t g_knob_wave_start_time;
extern uint8_t  g_knob_wave_speed;

#define KNOB_WAVE_NONE  0
#define KNOB_WAVE_LEFT  1
#define KNOB_WAVE_RIGHT 2
#define KNOB_WAVE_BOTH  3

static const uint8_t knob_wave_left_leds[] = {12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
#define KNOB_WAVE_LEFT_COUNT 13
static const uint8_t knob_wave_right_leds[] = {13, 14, 15, 16, 17, 18, 19};
#define KNOB_WAVE_RIGHT_COUNT 7

static bool REACTIVE_FADE_DUAL(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    uint8_t val = rgb_matrix_config.hsv.v;

    uint32_t wave_elapsed = timer_elapsed32(g_knob_wave_start_time);
    uint16_t wave_total_duration_left  = (uint16_t)g_knob_wave_speed * KNOB_WAVE_LEFT_COUNT;
    uint16_t wave_total_duration_right = (uint16_t)g_knob_wave_speed * KNOB_WAVE_RIGHT_COUNT;

    bool wave_active_left  = (g_knob_wave_direction == KNOB_WAVE_LEFT || g_knob_wave_direction == KNOB_WAVE_BOTH)
                             && wave_elapsed < wave_total_duration_left + g_reactive_fade_duration;
    bool wave_active_right = (g_knob_wave_direction == KNOB_WAVE_RIGHT || g_knob_wave_direction == KNOB_WAVE_BOTH)
                             && wave_elapsed < wave_total_duration_right + g_reactive_fade_duration;

    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();

        bool     wave_hit = false;
        uint32_t led_wave_elapsed = 0;

        if (wave_active_left) {
            for (uint8_t w = 0; w < KNOB_WAVE_LEFT_COUNT; w++) {
                if (knob_wave_left_leds[w] == i) {
                    uint32_t led_trigger_time = (uint32_t)g_knob_wave_speed * w;
                    if (wave_elapsed >= led_trigger_time) {
                        led_wave_elapsed = wave_elapsed - led_trigger_time;
                        if (led_wave_elapsed < g_reactive_fade_duration) {
                            wave_hit = true;
                        }
                    }
                    break;
                }
            }
        }

        if (!wave_hit && wave_active_right) {
            for (uint8_t w = 0; w < KNOB_WAVE_RIGHT_COUNT; w++) {
                if (knob_wave_right_leds[w] == i) {
                    uint32_t led_trigger_time = (uint32_t)g_knob_wave_speed * w;
                    if (wave_elapsed >= led_trigger_time) {
                        led_wave_elapsed = wave_elapsed - led_trigger_time;
                        if (led_wave_elapsed < g_reactive_fade_duration) {
                            wave_hit = true;
                        }
                    }
                    break;
                }
            }
        }

        if (wave_hit) {
            uint8_t progress = (uint8_t)((led_wave_elapsed * 255) / g_reactive_fade_duration);

            int16_t h_diff = (int16_t)g_reactive_fade_bg_h - (int16_t)g_reactive_fade_fg_h;
            if (h_diff > 127) h_diff -= 256;
            if (h_diff < -128) h_diff += 256;
            uint8_t h = g_reactive_fade_fg_h + (int16_t)(h_diff * progress) / 255;

            int16_t s_diff = (int16_t)g_reactive_fade_bg_s - (int16_t)g_reactive_fade_fg_s;
            uint8_t s = g_reactive_fade_fg_s + (int16_t)(s_diff * progress) / 255;

            hsv_t hsv = {h, s, val};
            rgb_t rgb = hsv_to_rgb(hsv);
            rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
        } else if (g_key_pressed_state[i]) {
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
