# Keychron Q6 Max - Custom QMK Firmware

## Project Focus

This repo contains QMK firmware for a **Keychron Q6 Max ANSI Encoder** keyboard. The primary work happens in the custom keymap:

```
keyboards/keychron/q6_max/ansi_encoder/keymaps/custom/
```

### Custom Effect: REACTIVE_FADE_DUAL

A custom RGB matrix effect combining:
1. **Reactive fade on keypress** - keys light up in a foreground color on press and fade to a background color over a configurable duration.
2. **Knob wave effect** - rotating the encoder triggers a wave that propagates along the top row (LEDs 0-19, y=0):
   - Counter-clockwise rotation: wave goes left (LEDs 12→0, starting nearest the knob)
   - Clockwise rotation: wave goes right (LEDs 13→19, starting nearest the knob)
   - Knob press: both directions simultaneously

### File Layout

| File | Purpose |
|------|---------|
| `config.h` | Defines defaults (colors, fade duration, wave speed) and EEPROM config size |
| `keymap.c` | Keymap layers, encoder map, knob wave/key-press state tracking, VIA/EEPROM persistence |
| `rgb_matrix_user.inc` | The `REACTIVE_FADE_DUAL` RGB matrix effect implementation |
| `q6_max_ansi_encoder_custom.json` | VIA JSON definition (load in VIA app to configure effect params) |
| `rules.mk` | Enables VIA and custom RGB matrix effects |

### Key Technical Details

- **Top row LED layout**: LEDs 0-12 are left of the knob (ESC through F12 area), LEDs 13-19 are right (PrtSc through numpad top keys). The knob sits at matrix position (row=0, col=13) which has NO_LED.
- **Encoder events**: Detected via `IS_ENCODEREVENT(record->event)` and `record->event.type` (ENCODER_CW_EVENT / ENCODER_CCW_EVENT). The knob press is a regular key event at row=0, col=13.
- **VIA custom config**: 7 bytes in EEPROM — bg_h, bg_s, fg_h, fg_s, duration(2 bytes), wave_speed.
- **Wave speed**: Milliseconds delay between each successive LED activation (default 40ms).

## Build & Flash

### Prerequisites

The ARM toolchain is installed via Homebrew but not linked. Both packages are needed:
- `arm-none-eabi-gcc@8` (compiler)
- `arm-none-eabi-binutils` (linker, archiver)

### Compile

```bash
export PATH="/opt/homebrew/Cellar/arm-none-eabi-gcc@8/8.5.0_2/bin:/opt/homebrew/Cellar/arm-none-eabi-binutils/2.41/bin:$PATH"
make keychron/q6_max/ansi_encoder:custom
```

### Flash

Put the keyboard into DFU mode first (hold ESC while plugging in USB, or use the physical reset button on the back), then:

```bash
export PATH="/opt/homebrew/Cellar/arm-none-eabi-gcc@8/8.5.0_2/bin:/opt/homebrew/Cellar/arm-none-eabi-binutils/2.41/bin:$PATH"
make keychron/q6_max/ansi_encoder:custom:flash
```

The bootloader is `stm32-dfu` and flashing uses `dfu-util`.

### One-liner (compile + flash)

```bash
export PATH="/opt/homebrew/Cellar/arm-none-eabi-gcc@8/8.5.0_2/bin:/opt/homebrew/Cellar/arm-none-eabi-binutils/2.41/bin:$PATH" && make keychron/q6_max/ansi_encoder:custom:flash
```

## VIA Configuration

Load `q6_max_ansi_encoder_custom.json` into the VIA app (usevia.app) to get UI controls for:
- Background color (hue + saturation)
- Foreground color (hue + saturation)
- Fade duration (50-2000ms)
- Knob wave speed (10-200ms per key)
