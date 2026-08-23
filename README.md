# KUBIX

A tiny monochrome falling-block puzzle for Arduino Nano/Uno and a 128×64 SSD1306 OLED.

![KUBIX start screen](assets/splash.jpg)

Part of **Gearback** — a small collection of self-contained Arduino/OLED games built around the same compact three-button setup.

This is an original hobby project and is not affiliated with any third-party game or brand.

## Highlights

- Falling-block puzzle gameplay
- Piece preview and compact statistics UI
- Score, cleared lines, and elapsed time
- EEPROM-backed high score
- Start, menu, about, and standby flows
- Designed for ATmega328P-class boards

## Hardware

- Arduino Nano or Uno (ATmega328P)
- 128×64 SSD1306 OLED over I2C, default address `0x3C`
- Three momentary buttons

### Libraries

- Adafruit GFX Library
- Adafruit SSD1306
- Wire (bundled with Arduino)
- EEPROM (bundled on AVR)

## Wiring

| Function | Pin |
| --- | --- |
| OLED SDA | A4 |
| OLED SCL | A5 |
| OLED VCC | 5V |
| OLED GND | GND |
| Move left | D6 |
| Move right | D7 |
| Rotate / menu / sleep | D3 |

Buttons use the MCU's internal pull-ups and are active-low.

## Build and upload

1. Open `KUBIX.ino` in Arduino IDE or build it with Arduino CLI.
2. Select an Arduino Nano or Uno with an ATmega328P.
3. Install the required Adafruit libraries.
4. Select the correct serial port and upload.

Some Nano clones may require the **Old Bootloader** processor option.

## Controls

- Hold D6: move left, with auto-repeat
- Hold D7: move right, with auto-repeat
- D3 short press during gameplay: rotate piece
- D3 long press on the start screen: open menu
- D3 short press on the start screen: standby / wake

## Repository layout

- `KUBIX.ino` — complete game sketch
- `assets/` — source/reference artwork used while designing the monochrome presentation

The 128×64 start background and runtime graphics are embedded directly in the sketch.

## License

MIT — see `LICENSE`.
