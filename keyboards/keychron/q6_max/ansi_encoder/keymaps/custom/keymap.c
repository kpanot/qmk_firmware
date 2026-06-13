#include QMK_KEYBOARD_H
#include "keychron_common.h"

enum layers {
    MAC_BASE,
    MAC_FN,
    WIN_BASE,
    WIN_FN,
};

#define FN_MAC MO(MAC_FN)
#define FN_WIN MO(WIN_FN)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [MAC_BASE] = LAYOUT_109_ansi(
        KC_ESC,   KC_BRID,  KC_BRIU,  KC_MCTRL, KC_LNPAD, UG_VALD,  UG_VALU,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  KC_MUTE,  KC_SNAP,  KC_SIRI,  UG_NEXT,  KC_F13,   KC_F14,   KC_F15,   KC_F16,
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  KC_INS,   KC_HOME,  KC_PGUP,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,  KC_DEL,   KC_END,   KC_PGDN,  KC_P7,    KC_P8,    KC_P9,
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,                                 KC_P4,    KC_P5,    KC_P6,    KC_PPLS,
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,            KC_RSFT,            KC_UP,              KC_P1,    KC_P2,    KC_P3,
        KC_LCTL,  KC_LOPTN, KC_LCMMD,                               KC_SPC,                                 KC_RCMMD, KC_ROPTN, FN_MAC,   KC_RCTL,  KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_P0,              KC_PDOT,  KC_PENT),

    [MAC_FN] = LAYOUT_109_ansi(
        _______,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   UG_TOGG,  _______,  _______,  UG_TOGG,  _______,  _______,  _______,  _______,
        _______,  BT_HST1,  BT_HST2,  BT_HST3,  P2P4G,    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        UG_TOGG,  UG_NEXT,  UG_VALU,  UG_HUEU,  UG_SATU,  UG_SPDU,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  UG_PREV,  UG_VALD,  UG_HUED,  UG_SATD,  UG_SPDD,  _______,  _______,  _______,  _______,  _______,  _______,            _______,                                _______,  _______,  _______,  _______,
        _______,            _______,  _______,  _______,  _______,  BAT_LVL,  _______,  _______,  _______,  _______,  _______,            _______,            _______,            _______,  _______,  _______,
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______),

    [WIN_BASE] = LAYOUT_109_ansi(
        KC_ESC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_MUTE,  KC_PSCR,  KC_CTANA, UG_NEXT,  _______,  _______,  _______,  _______,
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  KC_INS,   KC_HOME,  KC_PGUP,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,  KC_DEL,   KC_END,   KC_PGDN,  KC_P7,    KC_P8,    KC_P9,
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,                                 KC_P4,    KC_P5,    KC_P6,    KC_PPLS,
        KC_LSFT,            KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,            KC_RSFT,            KC_UP,              KC_P1,    KC_P2,    KC_P3,
        KC_LCTL,  KC_LWIN,  KC_LALT,                                KC_SPC,                                 KC_RALT,  KC_RWIN,  FN_WIN,   KC_RCTL,  KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_P0,              KC_PDOT,  KC_PENT),

    [WIN_FN] = LAYOUT_109_ansi(
        _______,  KC_BRID,  KC_BRIU,  KC_TASK,  KC_FILE,  UG_VALD,  UG_VALU,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  UG_TOGG,  _______,  _______,  UG_TOGG,  _______,  _______,  _______,  _______,
        _______,  BT_HST1,  BT_HST2,  BT_HST3,  P2P4G,    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        UG_TOGG,  UG_NEXT,  UG_VALU,  UG_HUEU,  UG_SATU,  UG_SPDU,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  UG_PREV,  UG_VALD,  UG_HUED,  UG_SATD,  UG_SPDD,  _______,  _______,  _______,  _______,  _______,  _______,            _______,                                _______,  _______,  _______,  _______,
        _______,            _______,  _______,  _______,  _______,  BAT_LVL,  _______,  _______,  _______,  _______,  _______,            _______,            _______,            _______,  _______,  _______,
        _______,  _______,  _______,                                _______,                                _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______)
};

// clang-format on
#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][2] = {
    [MAC_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [MAC_FN]   = {ENCODER_CCW_CW(UG_VALD, UG_VALU)},
    [WIN_BASE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [WIN_FN]   = {ENCODER_CCW_CW(UG_VALD, UG_VALU)},
};
#endif // ENCODER_MAP_ENABLE

// --- Reactive Fade Dual: per-key state ---

bool     g_key_pressed_state[RGB_MATRIX_LED_COUNT];
uint32_t g_key_release_time[RGB_MATRIX_LED_COUNT];

uint8_t  g_reactive_fade_bg_h;
uint8_t  g_reactive_fade_bg_s;
uint8_t  g_reactive_fade_fg_h;
uint8_t  g_reactive_fade_fg_s;
uint16_t g_reactive_fade_duration;

// --- Knob wave state ---

#define KNOB_WAVE_NONE  0
#define KNOB_WAVE_LEFT  1
#define KNOB_WAVE_RIGHT 2
#define KNOB_WAVE_BOTH  3

uint8_t  g_knob_wave_direction;
uint32_t g_knob_wave_start_time;
uint8_t  g_knob_wave_speed;

// --- EEPROM / VIA ---

enum reactive_fade_dual_value_id {
    id_rf_bg_color    = 1,
    id_rf_fg_color    = 2,
    id_rf_duration    = 3,
    id_rf_wave_speed  = 4,
};

static void reactive_fade_dual_load_defaults(void) {
    g_reactive_fade_bg_h     = REACTIVE_FADE_DUAL_DEFAULT_BG_H;
    g_reactive_fade_bg_s     = REACTIVE_FADE_DUAL_DEFAULT_BG_S;
    g_reactive_fade_fg_h     = REACTIVE_FADE_DUAL_DEFAULT_FG_H;
    g_reactive_fade_fg_s     = REACTIVE_FADE_DUAL_DEFAULT_FG_S;
    g_reactive_fade_duration = REACTIVE_FADE_DUAL_DEFAULT_DURATION;
    g_knob_wave_speed        = REACTIVE_FADE_DUAL_DEFAULT_WAVE_SPEED;
}

static void reactive_fade_dual_load_eeprom(void) {
    uint8_t config[VIA_EEPROM_CUSTOM_CONFIG_SIZE];
    via_read_custom_config(config, 0, VIA_EEPROM_CUSTOM_CONFIG_SIZE);

    g_reactive_fade_bg_h     = config[0];
    g_reactive_fade_bg_s     = config[1];
    g_reactive_fade_fg_h     = config[2];
    g_reactive_fade_fg_s     = config[3];
    g_reactive_fade_duration = ((uint16_t)config[4] << 8) | config[5];
    g_knob_wave_speed        = config[6];

    if (g_reactive_fade_duration == 0 || g_reactive_fade_duration > 2000) {
        reactive_fade_dual_load_defaults();
    }
    if (g_knob_wave_speed == 0 || g_knob_wave_speed > 200) {
        g_knob_wave_speed = REACTIVE_FADE_DUAL_DEFAULT_WAVE_SPEED;
    }
}

static void reactive_fade_dual_save_eeprom(void) {
    uint8_t config[VIA_EEPROM_CUSTOM_CONFIG_SIZE];
    config[0] = g_reactive_fade_bg_h;
    config[1] = g_reactive_fade_bg_s;
    config[2] = g_reactive_fade_fg_h;
    config[3] = g_reactive_fade_fg_s;
    config[4] = g_reactive_fade_duration >> 8;
    config[5] = g_reactive_fade_duration & 0xFF;
    config[6] = g_knob_wave_speed;
    via_update_custom_config(config, 0, VIA_EEPROM_CUSTOM_CONFIG_SIZE);
}

static void reactive_fade_dual_set_value(uint8_t value_id, uint8_t *value_data) {
    switch (value_id) {
        case id_rf_bg_color:
            g_reactive_fade_bg_h = value_data[0];
            g_reactive_fade_bg_s = value_data[1];
            break;
        case id_rf_fg_color:
            g_reactive_fade_fg_h = value_data[0];
            g_reactive_fade_fg_s = value_data[1];
            break;
        case id_rf_duration:
            g_reactive_fade_duration = ((uint16_t)value_data[0] << 8) | value_data[1];
            break;
        case id_rf_wave_speed:
            g_knob_wave_speed = value_data[0];
            break;
    }
}

static void reactive_fade_dual_get_value(uint8_t value_id, uint8_t *value_data) {
    switch (value_id) {
        case id_rf_bg_color:
            value_data[0] = g_reactive_fade_bg_h;
            value_data[1] = g_reactive_fade_bg_s;
            break;
        case id_rf_fg_color:
            value_data[0] = g_reactive_fade_fg_h;
            value_data[1] = g_reactive_fade_fg_s;
            break;
        case id_rf_duration:
            value_data[0] = g_reactive_fade_duration >> 8;
            value_data[1] = g_reactive_fade_duration & 0xFF;
            break;
        case id_rf_wave_speed:
            value_data[0] = g_knob_wave_speed;
            break;
    }
}

void via_custom_value_command_kb(uint8_t *data, uint8_t length) {
    uint8_t *command_id = &data[0];
    uint8_t *channel_id = &data[1];
    uint8_t *value_id   = &data[2];
    uint8_t *value_data = &data[3];

    if (*channel_id != id_custom_channel) {
        *command_id = id_unhandled;
        return;
    }

    switch (*command_id) {
        case id_custom_set_value:
            reactive_fade_dual_set_value(*value_id, value_data);
            break;
        case id_custom_get_value:
            reactive_fade_dual_get_value(*value_id, value_data);
            break;
        case id_custom_save:
            reactive_fade_dual_save_eeprom();
            break;
        default:
            *command_id = id_unhandled;
            break;
    }
}

// --- Initialization ---

void keyboard_post_init_user(void) {
    reactive_fade_dual_load_eeprom();

    memset(g_key_pressed_state, 0, sizeof(g_key_pressed_state));
    uint32_t now = timer_read32();
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        g_key_release_time[i] = now - 10000;
    }

    g_knob_wave_direction = KNOB_WAVE_NONE;
    g_knob_wave_start_time = 0;
}

// --- Key press/release tracking ---

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_keychron_common(keycode, record)) {
        return false;
    }

    uint8_t row = record->event.key.row;
    uint8_t col = record->event.key.col;

    if (IS_ENCODEREVENT(record->event)) {
        if (record->event.pressed) {
            if (record->event.type == ENCODER_CCW_EVENT) {
                g_knob_wave_direction  = KNOB_WAVE_LEFT;
                g_knob_wave_start_time = timer_read32();
            } else if (record->event.type == ENCODER_CW_EVENT) {
                g_knob_wave_direction  = KNOB_WAVE_RIGHT;
                g_knob_wave_start_time = timer_read32();
            }
        }
        return true;
    }

    if (row == 0 && col == 13) {
        if (record->event.pressed) {
            g_knob_wave_direction  = KNOB_WAVE_BOTH;
            g_knob_wave_start_time = timer_read32();
        }
    }

    uint8_t led_index = g_led_config.matrix_co[row][col];

    if (led_index != NO_LED && led_index < RGB_MATRIX_LED_COUNT) {
        if (record->event.pressed) {
            g_key_pressed_state[led_index] = true;
        } else {
            g_key_pressed_state[led_index] = false;
            g_key_release_time[led_index]  = timer_read32();
        }
    }

    return true;
}
