// Stack12 v15 (ASCII-only): About page implemented (size 1, centered, two lines).
// Other behavior unchanged: MENU selection reset + gate, standby, GO centered, EEPROM hiscore.

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <EEPROM.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Buttons
#define BTN_ROT   3   // D3
#define BTN_LEFT  6   // D6
#define BTN_RIGHT 7   // D7

// kubix_bg.h - 1bpp 128x64 bitmap for Adafruit_GFX drawBitmap
#pragma once
#include <Arduino.h>
#include <avr/pgmspace.h>
const uint8_t kubix_bg_bits[] PROGMEM = {
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x8F, 0xF1, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x37, 0xEC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xF0,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xC0,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x1C,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x34,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x6C,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x9C,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0xE4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xF8,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x49, 0x30, 0x00, 0x00, 0x00, 0x08, 0x80, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC9, 0x32, 0x56, 0xEC, 0x44, 0x6E, 0xA0, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x69, 0x25, 0x54, 0xAC, 0x22, 0xEA, 0x10, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA5, 0x22, 0x74, 0xAE, 0xEE, 0x6A, 0x70, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1C, 0x0F, 0x0E, 0x03, 0x87, 0xFF, 0x01, 0xC3, 0xC0, 0x70, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1C, 0x1E, 0x0E, 0x03, 0x87, 0xFF, 0x81, 0xC1, 0xE0, 0xF0, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1C, 0x1C, 0x0E, 0x03, 0x87, 0xFF, 0xC1, 0xC0, 0xE1, 0xE0, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1C, 0x3C, 0x0E, 0x03, 0x87, 0x81, 0xC1, 0xC0, 0xF1, 0xC0, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1C, 0x78, 0x0E, 0x03, 0x87, 0x01, 0xC1, 0xC0, 0x73, 0xC0, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1C, 0xF0, 0x0E, 0x03, 0x87, 0x01, 0xC1, 0xC0, 0x3F, 0x80, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1C, 0xE0, 0x0E, 0x03, 0x87, 0x83, 0xC1, 0xC0, 0x3F, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1F, 0xE0, 0x0E, 0x03, 0x87, 0xFF, 0x81, 0xC0, 0x1F, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1F, 0xF0, 0x0E, 0x03, 0x87, 0xFF, 0x81, 0xC0, 0x1F, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1F, 0xF0, 0x0E, 0x03, 0x87, 0x83, 0xC1, 0xC0, 0x3F, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1F, 0x78, 0x0E, 0x03, 0x87, 0x01, 0xE1, 0xC0, 0x3F, 0x80, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1E, 0x3C, 0x0E, 0x03, 0x87, 0x00, 0xE1, 0xC0, 0x73, 0xC0, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1C, 0x3C, 0x0E, 0x03, 0x87, 0x01, 0xE1, 0xC0, 0xF1, 0xC0, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1C, 0x1E, 0x0F, 0x07, 0x87, 0x81, 0xE1, 0xC0, 0xE1, 0xE0, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1C, 0x0E, 0x07, 0xFF, 0x07, 0xFF, 0xC1, 0xC1, 0xE0, 0xF0, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x1C, 0x0F, 0x03, 0xFE, 0x07, 0xFF, 0x81, 0xC3, 0xC0, 0x70, 0x00, 0x00, 0x00,
0x01, 0x80, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x0F, 0xE4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x03, 0xC4, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x30, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0,
0x3C, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xF8,
0x3E, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xE0,
0x3E, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x06,
0x3E, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x1E,
0x3E, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x78, 0x3E,
0x1E, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xBE,
0x06, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x07, 0xBE,
0x31, 0x8F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x0F, 0xBE,
0x3C, 0x1F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x04, 0x0F, 0xB8,
0x3E, 0x04, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0xEF, 0xA0,
0x3E, 0xF0, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0xEF, 0x80,
0x3E, 0xF8, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0xEE, 0x00,
0x3E, 0xF8, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0xE8, 0x00,
0x0E, 0xF8, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0xE0, 0x00,
0x02, 0xF8, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC3, 0xC0, 0x00,
0x00, 0x78, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32, 0x00, 0x00,
0x00, 0x09, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00,
0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

const uint16_t kubix_bg_width = 128;
const uint16_t kubix_bg_height = 64;

// Pages
enum Page { PAGE_START = 0, PAGE_GAME = 1, PAGE_GAMEOVER = 2, PAGE_STANDBY = 3, PAGE_MENU = 4, PAGE_ABOUT = 5 };
Page page = PAGE_START;

// Start page input gate
enum StartGate { SG_WAIT_RELEASE = 0, SG_WAIT_PRESS = 1 };
StartGate startGate = SG_WAIT_RELEASE;

// Menu input gate
StartGate menuGate = SG_WAIT_RELEASE;

// Blink
bool blinkOn = true;
unsigned long blinkMs = 0;

// Board params
const uint8_t COLS = 12;
const uint8_t ROWS = 15;
const uint8_t CELL = 4;
const uint8_t BOARD_W = COLS * CELL;   // 48
const uint8_t BOARD_H = ROWS * CELL;   // 60
const uint8_t BOARD_X = (SCREEN_WIDTH  - BOARD_W) / 2;  // 40
const uint8_t BOARD_Y = (SCREEN_HEIGHT - BOARD_H) / 2;  // 2

// Preview box (NEXT) top-aligned with board
const uint8_t PREV_SIZE = 20;
const uint8_t PREV_X = BOARD_X + BOARD_W + 4;
const uint8_t PREV_Y = BOARD_Y;

// Score UI: right-aligned to the left of board with same 4px offset
const uint8_t SCORE_X_RIGHT = BOARD_X - 4;
const uint8_t SCORE_Y = BOARD_Y + 8;

// Board data
uint8_t board[ROWS][COLS];  // 0 empty, 1 filled

// Piece kinds
enum PieceKind : uint8_t { PK_I3=0, PK_L3, PK_U5, PK_PLUS, PK_COUNT };

struct PieceSpec {
  PieceKind kind;
  uint8_t rot; // 0..3
};

struct PieceState {
  int8_t x, y;   // origin in board coords (top-left of normalized bbox)
  PieceSpec spec;
} cur, nextP;

// Score
uint32_t score = 0;
uint32_t highScore = 0;
bool newHigh = false;

// Gravity
unsigned long fallMs = 0;
// Start time of current game session
unsigned long gameStartMs = 0;
uint16_t fallInterval = 350; // ms

// Total cleared rows for dynamic difficulty
uint32_t clearedRowsTotal = 0;

// EEPROM layout
const uint16_t HS_MAGIC = 0x5358; // 'SX'
const int EE_OFF_MAGIC = 0;       // uint16_t
const int EE_OFF_HISCORE = 2;     // uint32_t

// Menu
enum MenuItem : uint8_t { MI_ABOUT=0, MI_RESET_HS=1, MI_BACK=2, MI_COUNT=3 };
uint8_t menuIndex = 0;

// Helpers
static inline bool anyPressed(bool a, bool b, bool c) { return a || b || c; }
static inline bool allReleased(bool a, bool b, bool c) { return !(a || b || c); }

void eepromLoadHigh() {
  uint16_t m;
  EEPROM.get(EE_OFF_MAGIC, m);
  if (m == HS_MAGIC) {
    EEPROM.get(EE_OFF_HISCORE, highScore);
  } else {
    highScore = 0;
    EEPROM.put(EE_OFF_MAGIC, HS_MAGIC);
    EEPROM.put(EE_OFF_HISCORE, highScore);
  }
}

void eepromSaveHigh() {
  EEPROM.put(EE_OFF_HISCORE, highScore);
}

void drawLeftAligned(int16_t xLeft, int16_t y, const char* s) {
  display.setCursor(xLeft, y);
  display.print(s);
}

void drawCentered(const char* s, int16_t y) {
  int16_t x1, y1; uint16_t w, h;
  display.getTextBounds((char*)s, 0, y, &x1, &y1, &w, &h);
  int16_t x = (SCREEN_WIDTH - (int)w) / 2;
  display.setCursor(x, y);
  display.print(s);
}

void measure(const char* s, uint16_t &w, uint16_t &h) {
  int16_t x1, y1;
  display.getTextBounds((char*)s, 0, 0, &x1, &y1, &w, &h);
}

void resetBoard() {
  for (uint8_t r=0; r<ROWS; ++r)
    for (uint8_t c=0; c<COLS; ++c)
      board[r][c] = 0;
  score = 0;
}

// Base shapes at rot=0
const uint8_t MAX_BLOCKS = 5;
uint8_t shapeCount(PieceKind k) {
  switch(k){
    case PK_I3:   return 3;
    case PK_L3:   return 3;
    case PK_U5:   return 5;
    case PK_PLUS: return 5;
    default: return 0;
  }
}

void shapeBase(PieceKind k, int8_t xs[], int8_t ys[]) {
  switch(k){
    case PK_I3:   xs[0]=0; ys[0]=0; xs[1]=1; ys[1]=0; xs[2]=2; ys[2]=0; break;
    case PK_L3:   xs[0]=0; ys[0]=0; xs[1]=0; ys[1]=1; xs[2]=1; ys[2]=1; break;
    case PK_U5:   xs[0]=0; ys[0]=0; xs[1]=2; ys[1]=0; xs[2]=0; ys[2]=1; xs[3]=1; ys[3]=1; xs[4]=2; ys[4]=1; break;
    case PK_PLUS: xs[0]=1; ys[0]=0; xs[1]=0; ys[1]=1; xs[2]=1; ys[2]=1; xs[3]=2; ys[3]=1; xs[4]=1; ys[4]=2; break;
    default: break;
  }
}

void normalize(int8_t xs[], int8_t ys[], uint8_t n, uint8_t &w, uint8_t &h) {
  int8_t minx = xs[0], miny = ys[0], maxx = xs[0], maxy = ys[0];
  for (uint8_t i=1; i<n; ++i) {
    if (xs[i]<minx) minx=xs[i];
    if (ys[i]<miny) miny=ys[i];
    if (xs[i]>maxx) maxx=xs[i];
    if (ys[i]>maxy) maxy=ys[i];
  }
  for (uint8_t i=0; i<n; ++i) { xs[i]-=minx; ys[i]-=miny; }
  w = (uint8_t)(maxx - minx + 1);
  h = (uint8_t)(maxy - miny + 1);
}

void rotatedShape(PieceKind k, uint8_t rot, int8_t xs[], int8_t ys[], uint8_t &n, uint8_t &w, uint8_t &h) {
  n = shapeCount(k);
  shapeBase(k, xs, ys);
  for (uint8_t r=0; r<(rot%4); ++r) {
    for (uint8_t i=0; i<n; ++i) {
      int8_t x = xs[i], y = ys[i];
      xs[i] = y;
      ys[i] = -x;
    }
    normalize(xs, ys, n, w, h);
  }
  normalize(xs, ys, n, w, h);
}

void randomizeNext() {
  nextP.spec.kind = (PieceKind)(random(0, PK_COUNT));
  nextP.spec.rot  = (uint8_t)random(0, 4);
}

void spawnPiece() {
  cur.spec = nextP.spec;
  int8_t xs[MAX_BLOCKS], ys[MAX_BLOCKS]; uint8_t n,w,h;
  rotatedShape(cur.spec.kind, cur.spec.rot, xs, ys, n, w, h);
  cur.x = (int8_t)((COLS - w)/2);
  cur.y = -1;
  randomizeNext();
}

bool collidesAt(int nx, int ny, PieceKind k, uint8_t nrot) {
  int8_t xs[MAX_BLOCKS], ys[MAX_BLOCKS]; uint8_t n,w,h;
  rotatedShape(k, nrot, xs, ys, n, w, h);
  for (uint8_t i=0; i<n; ++i) {
    int x = nx + xs[i];
    int y = ny + ys[i];
    if (x < 0 || x >= COLS) return true;
    if (y >= ROWS) return true;
    if (y >= 0 && board[y][x]) return true;
  }
  return false;
}

bool collides(int nx, int ny, uint8_t nrot) {
  return collidesAt(nx, ny, cur.spec.kind, nrot);
}

void lockPiece() {
  int8_t xs[MAX_BLOCKS], ys[MAX_BLOCKS]; uint8_t n,w,h;
  rotatedShape(cur.spec.kind, cur.spec.rot, xs, ys, n, w, h);
  for (uint8_t i=0; i<n; ++i) {
    int x = cur.x + xs[i];
    int y = cur.y + ys[i];
    if (y >= 0 && y < ROWS && x >= 0 && x < COLS) board[y][x] = 1;
  }
}

uint8_t clearFullRows() {
  uint8_t cleared = 0;
  for (int r = ROWS-1; r >= 0; --r) {
    bool full = true;
    for (int c = 0; c < COLS; ++c) {
      if (!board[r][c]) { full = false; break; }
    }
    if (full) {
      ++cleared;
      for (int rr = r; rr > 0; --rr) {
        for (int c = 0; c < COLS; ++c) board[rr][c] = board[rr-1][c];
      }
      for (int c = 0; c < COLS; ++c) board[0][c] = 0;
      ++r;
    }
  }
  return cleared;
}

// Rendering helpers
void drawCell(int cx, int cy) {
  int px = BOARD_X + cx*CELL;
  int py = BOARD_Y + cy*CELL;
  display.drawRect(px, py, CELL, CELL, SSD1306_WHITE);
}

void drawBoardAndPiece() {
  display.drawRect(BOARD_X-1, BOARD_Y-1, BOARD_W+2, BOARD_H+2, SSD1306_WHITE);
  for (uint8_t r=0; r<ROWS; ++r)
    for (uint8_t c=0; c<COLS; ++c)
      if (board[r][c]) drawCell(c, r);
  int8_t xs[MAX_BLOCKS], ys[MAX_BLOCKS]; uint8_t n,w,h;
  rotatedShape(cur.spec.kind, cur.spec.rot, xs, ys, n, w, h);
  for (uint8_t i=0; i<n; ++i) {
    int cx = cur.x + xs[i];
    int cy = cur.y + ys[i];
    if (cy >= 0 && cy < ROWS && cx >= 0 && cx < COLS) drawCell(cx, cy);
  }
}

void drawNextBox() {
  display.drawRect(PREV_X, PREV_Y, PREV_SIZE, PREV_SIZE, SSD1306_WHITE);
  int8_t xs[MAX_BLOCKS], ys[MAX_BLOCKS]; uint8_t n,w,h;
  rotatedShape(nextP.spec.kind, nextP.spec.rot, xs, ys, n, w, h);
  int px0 = PREV_X + (int)( (PREV_SIZE - (int)w*CELL) / 2 );
  int py0 = PREV_Y + (int)( (PREV_SIZE - (int)h*CELL) / 2 );
  for (uint8_t i=0; i<n; ++i) {
    int px = px0 + xs[i]*CELL;
    int py = py0 + ys[i]*CELL;
    display.drawRect(px, py, CELL, CELL, SSD1306_WHITE);
  }

}
void drawCurrentPieceBox(int x, int y, int size) {
  // Draw the currently falling piece centered in a size x size area, no outer border
  int8_t xs[5], ys[5]; uint8_t n,w,h;
  rotatedShape(cur.spec.kind, cur.spec.rot, xs, ys, n, w, h);
  int px0 = x + (int)((size - (int)w*CELL) / 2);
  int py0 = y + (int)((size - (int)h*CELL) / 2);
  for (uint8_t i=0; i<n; ++i) {
    int px = px0 + xs[i]*CELL;
    int py = py0 + ys[i]*CELL;
    display.drawRect(px, py, CELL, CELL, SSD1306_WHITE);
  }
}

// START page: D6/D7 start; D3 short=standby; D3 long=menu
void pageStart(bool leftPressed, bool rightPressed, bool rotPressed) {
  static bool rotWasDown = false;
  static unsigned long rotDownAt = 0;
  bool none = allReleased(leftPressed, rightPressed, rotPressed);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  // Background image on START
  display.drawBitmap(0, 0, kubix_bg_bits, kubix_bg_width, kubix_bg_height, SSD1306_WHITE);
  // High score top-left
  { char hsbuf[24]; snprintf(hsbuf, sizeof(hsbuf), "HS: %lu", (unsigned long)highScore); drawLeftAligned(2, 2, hsbuf); }
  if (blinkOn) drawCentered("press any key", 45);
  display.display();

  // Start-gate
  if (startGate == SG_WAIT_RELEASE) {
    if (none) startGate = SG_WAIT_PRESS;
  } else {
    if (rotPressed && !rotWasDown) {
      rotDownAt = millis();
    } else if (!rotPressed && rotWasDown) {
      unsigned long dur = millis() - rotDownAt;
      if (dur >= 600) {
        // Enter MENU: reset selection and gate
        menuIndex = 0;
        menuGate = SG_WAIT_RELEASE;
        page = PAGE_MENU; return;
      } else {
        display.clearDisplay();
        display.setTextSize(2);
        drawCentered("Bye", (SCREEN_HEIGHT-16)/2);
        display.display();
        delay(1000);
        display.clearDisplay();
        display.display();
        display.ssd1306_command(SSD1306_DISPLAYOFF);
        page = PAGE_STANDBY;
        startGate = SG_WAIT_RELEASE;
        return;
      }
    }
    if (leftPressed || rightPressed) {
      resetBoard();
      randomizeNext();
      spawnPiece();
      clearedRowsTotal = 0;
      fallMs = millis();
      gameStartMs = millis();
      page = PAGE_GAME;
      return;
    }
  }
  rotWasDown = rotPressed;
}

// MENU page
void pageMenu(bool leftPressed, bool rightPressed, bool rotPressed) {
  static bool lWasDown=false, rWasDown=false, rotWasDown=false;
  bool none = allReleased(leftPressed, rightPressed, rotPressed);

  // Gate: require release once after entering
  if (menuGate == SG_WAIT_RELEASE) {
    if (none) menuGate = SG_WAIT_PRESS;
  } else {
    // Navigation edges
    if (leftPressed && !lWasDown) {
      if (menuIndex == 0) menuIndex = MI_COUNT-1; else --menuIndex;
    }
    if (rightPressed && !rWasDown) {
      menuIndex = (menuIndex + 1) % MI_COUNT;
    }
    // Select on D3 release
    if (!rotPressed && rotWasDown) {
      if (menuIndex == MI_ABOUT) {
        page = PAGE_ABOUT;
      } else if (menuIndex == MI_RESET_HS) {
        highScore = 0; eepromSaveHigh();
        page = PAGE_START; startGate = SG_WAIT_RELEASE;
      } else if (menuIndex == MI_BACK) {
        page = PAGE_START; startGate = SG_WAIT_RELEASE;
      }
    }
  }

  lWasDown = leftPressed; rWasDown = rightPressed; rotWasDown = rotPressed;

  // Render
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  int xLabel = 15;
  int xArrow = 5;
  int y0 = 18;
  int dy = 12;

  const char* labels[MI_COUNT] = { "About", "Reset Highscore", "Back" };
  for (uint8_t i=0; i<MI_COUNT; ++i) {
    int y = y0 + i*dy;
    if (i == menuIndex) drawLeftAligned(xArrow, y, ">");
    drawLeftAligned(xLabel, y, labels[i]);
  }
  display.display();
}

// ABOUT page (final content)
void pageAbout(bool leftPressed, bool rightPressed, bool rotPressed) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  // Two lines, centered
  // Compute vertical placement to center block of two lines (approx 8px height per line + 2px gap)
  const int lineH = 8;
  const int gap = 2;
  int totalH = lineH*2 + gap;
  int yTop = (SCREEN_HEIGHT - totalH) / 2;

  drawCentered("Created By", yTop);
  drawCentered("Ali Pournasseh", yTop + lineH + gap);

  display.display();

  // Any key returns to MENU; reset selection and gate
  if (leftPressed || rightPressed || rotPressed) {
    menuIndex = 0;
    menuGate = SG_WAIT_RELEASE;
    page = PAGE_MENU;
  }
}

void pageStandby(bool leftPressed, bool rightPressed, bool rotPressed) {
  if (rotPressed) {
    display.ssd1306_command(SSD1306_DISPLAYON);
    page = PAGE_START;
    startGate = SG_WAIT_RELEASE;
    display.clearDisplay();
    display.display();
  }
}

void drawBoardAndPiece();
void drawNextBox();
void drawCurrentPieceBox(int x, int y, int size);

void pageGame() {
  unsigned long now = millis();
  // Inputs
  static bool rWasDown = false;
  static unsigned long rFirst = 0, rLast = 0;
  bool rDown = (digitalRead(BTN_RIGHT) == LOW);
  if (rDown && !rWasDown) { rFirst = now; rLast = 0; if (!collides(cur.x + 1, cur.y, cur.spec.rot)) cur.x += 1; }
  else if (rDown) { if (now - rFirst > 300 && now - rLast > 120) { if (!collides(cur.x + 1, cur.y, cur.spec.rot)) cur.x += 1; rLast = now; } }
  rWasDown = rDown;

  static bool lWasDown = false;
  static unsigned long lFirst = 0, lLast = 0;
  bool lDown = (digitalRead(BTN_LEFT) == LOW);
  if (lDown && !lWasDown) { lFirst = now; lLast = 0; if (!collides(cur.x - 1, cur.y, cur.spec.rot)) cur.x -= 1; }
  else if (lDown) { if (now - lFirst > 300 && now - lLast > 120) { if (!collides(cur.x - 1, cur.y, cur.spec.rot)) cur.x -= 1; lLast = now; } }
  lWasDown = lDown;

  static bool rotWasDown = false;
  static unsigned long rotDownAt = 0;
  bool rotDown = (digitalRead(BTN_ROT) == LOW);
  if (rotDown && !rotWasDown) { rotDownAt = now; }
  else if (!rotDown && rotWasDown) { unsigned long dur = now - rotDownAt; if (dur < 400) { uint8_t nrot = (cur.spec.rot + 1) & 3; if (!collides(cur.x, cur.y, nrot)) cur.spec.rot = nrot; } }
  rotWasDown = rotDown;

  // Gravity + scoring
  if (now - fallMs >= fallInterval) {
    fallMs = now;
    if (!collides(cur.x, cur.y + 1, cur.spec.rot)) {
      cur.y += 1;
    } else {
      score += shapeCount(cur.spec.kind);
      lockPiece();
      uint8_t cleared = clearFullRows();
      if (cleared) {
        score += (uint32_t)cleared * 24UL;
        clearedRowsTotal += cleared;
      } 
      
      spawnPiece();
      if (collides(cur.x, cur.y, cur.spec.rot)) {
        newHigh = (score > highScore);
        if (newHigh) { highScore = score; eepromSaveHigh(); }
        page = PAGE_GAMEOVER;
      }
    }
  }

  // Draw
  display.clearDisplay();
  drawBoardAndPiece();
  drawNextBox();
  // Labels without colons and evenly spaced; Time value bottom-aligns with board.
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  int G = ((int)BOARD_H - 48) / 2; if (G < 0) G = 0; // gap between groups
  int yTimeVal   = BOARD_Y + BOARD_H - 8;   // bottom align (value line)
  int yTimeLabel = yTimeVal - 8;
  int yLinesLabel= yTimeLabel - (16 + G);
  int yLinesVal  = yLinesLabel + 8;
  int yScoreLabel= yLinesLabel - (16 + G);
  int yScoreVal  = yScoreLabel + 8;
  // Draw labels
  display.setCursor(SCORE_X_RIGHT - 6*5, yScoreLabel); display.print("Score");
  display.setCursor(SCORE_X_RIGHT - 6*5, yLinesLabel); display.print("Lines");
  display.setCursor(SCORE_X_RIGHT - 6*4, yTimeLabel);  display.print("Time");
  // Draw values
  { char sbuf[20]; snprintf(sbuf, sizeof(sbuf), "%lu", (unsigned long)score); int x = SCORE_X_RIGHT - 6*((int)strlen(sbuf)); display.setCursor(x, yScoreVal); display.print(sbuf); }
  { char lbuf[20]; snprintf(lbuf, sizeof(lbuf), "%lu", (unsigned long)clearedRowsTotal); int x = SCORE_X_RIGHT - 6*((int)strlen(lbuf)); display.setCursor(x, yLinesVal); display.print(lbuf); }
  { unsigned long elapsed = (millis() - gameStartMs) / 1000UL; unsigned long mm = elapsed / 60UL; unsigned long ss = elapsed % 60UL; char tbuf[8]; snprintf(tbuf, sizeof(tbuf), "%02lu:%02lu", mm, ss); int x = SCORE_X_RIGHT - 6*((int)strlen(tbuf)); display.setCursor(x, yTimeVal); display.print(tbuf); }

  // On the right of the board: show current Piece label and a 20x20 box without border containing the current piece
  drawLeftAligned(PREV_X, yLinesLabel, "Piece");
  drawCurrentPieceBox(PREV_X, yLinesLabel + 10, PREV_SIZE);

  display.display();
}

void pageGameOver(bool leftPressed, bool rightPressed, bool rotPressed) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  uint16_t wGO, hGO;
  int16_t yGO;
  measure("GAME OVER", wGO, hGO);
  yGO = (int16_t)((SCREEN_HEIGHT - (int)hGO) / 2);
  drawCentered("GAME OVER", yGO);

  if (newHigh) {
    display.setTextSize(1);
    int16_t yHS = yGO - 13; if (yHS < 0) yHS = 0;
    drawCentered("HIGH SCORE", yHS);
  }

  display.setTextSize(1);
  char buf[24];
  snprintf(buf, sizeof(buf), "SCORE: %lu", (unsigned long)score);
  int16_t ySC = yGO + (int16_t)hGO + 8; if (ySC > (SCREEN_HEIGHT - 8)) ySC = SCREEN_HEIGHT - 8;
  drawCentered(buf, ySC);

  display.display();

  if (leftPressed || rightPressed || rotPressed) {
    page = PAGE_START;
    startGate = SG_WAIT_RELEASE;
  }
}

void setup() {
  pinMode(BTN_ROT,   INPUT_PULLUP);
  pinMode(BTN_LEFT,  INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);

  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.print("Init...");
  display.display();

  eepromLoadHigh();

  randomSeed(analogRead(0));
  blinkMs = millis();
}

void loop() {
  bool leftPressed  = (digitalRead(BTN_LEFT)  == LOW);
  bool rightPressed = (digitalRead(BTN_RIGHT) == LOW);
  bool rotPressed   = (digitalRead(BTN_ROT)   == LOW);

  unsigned long now = millis();
  if (now - blinkMs >= 500) { blinkMs = now; blinkOn = !blinkOn; }

  switch (page) {
    case PAGE_START:    pageStart(leftPressed, rightPressed, rotPressed); break;
    case PAGE_GAME:     pageGame(); break;
    case PAGE_GAMEOVER: pageGameOver(leftPressed, rightPressed, rotPressed); break;
    case PAGE_STANDBY:  pageStandby(leftPressed, rightPressed, rotPressed); break;
    case PAGE_MENU:     pageMenu(leftPressed, rightPressed, rotPressed); break;
    case PAGE_ABOUT:    pageAbout(leftPressed, rightPressed, rotPressed); break;
  }
}
