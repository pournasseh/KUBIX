# Kubix (Arduino Game)

A compact falling-blocks puzzle for Arduino Nano/Uno with a 128x64 I2C SSD1306 OLED. It includes a start/menu/about flow, EEPROM high score, standby sleep, and a minimal UI with preview and stats (score, lines, time).

This is an original hobby project; not affiliated with any third-party brand. Recommended board: “Arduino Nano Super Mini” (ATmega328P).

## Requirements
- Arduino IDE or Arduino CLI
- Target board: Arduino Nano/Uno (ATmega328P)
- 128x64 SSD1306 OLED via I2C (default address 0x3C)
- Libraries:
  - Adafruit GFX Library
  - Adafruit SSD1306
  - Wire (bundled)
  - EEPROM (bundled on AVR)

Install libraries from Arduino IDE:
- Sketch → Include Library → Manage Libraries
- Search and install “Adafruit GFX Library” and “Adafruit SSD1306”

## Wiring (Nano/Uno)
- SSD1306 OLED (I2C):
  - SDA → A4
  - SCL → A5
  - VCC → 5V
  - GND → GND
- Buttons (internal pull-ups, active-LOW):
  - `BTN_LEFT` on D6 (move left)
  - `BTN_RIGHT` on D7 (move right)
  - `BTN_ROT` on D3 (rotate / short-press in game, long-press on Start to open menu; short-press on Start to sleep/wake)

Note: For other boards, adjust I2C pins accordingly.

## Repo Layout
- `project.ino`: main game sketch
- `src/`: assets (e.g., splash image; the sketch embeds a 128x64 bitmap for the start background)

## Build & Upload
1) Open `project.ino` in Arduino IDE.
2) Tools:
   - Board: Arduino Nano (or Uno)
   - Processor: ATmega328P (Old Bootloader if your Nano clone needs it)
   - Port: select the correct COM port
3) Ensure required libraries are installed.
4) Click Upload.

Notes:
- I2C address is `0x3C`; if your display differs, change it in `display.begin(...)`.
- High score is stored in EEPROM.
- Arduino IDE may prompt to rename the folder to match `project.ino`. You can accept or keep your folder and open the file directly.

## Controls
- D6 (hold): move left, with auto-repeat after a short delay
- D7 (hold): move right, with auto-repeat after a short delay
- D3 short-press (in-game): rotate piece
- D3 long-press (Start): open menu; D3 short-press (Start): sleep (press again to wake)

## License
MIT — see `LICENSE`.


