// Fysisk LED-layout för ledclock-kortet (25x9, 86 LED, -1 = ingen LED).
// Tre LED per segment. Dataslingan går siffra 1 -> siffra 2 -> kolon -> siffra 3 -> siffra 4.
// Segmentordning enligt kopplingsbilden: A, B, C, D, E, F, G.
// Ren C++ utan WLED-beroenden.
#pragma once
#include <stdint.h>

static const int LC_W_ = 25, LC_H_ = 9;
static const int LC_LED_COUNT_ = 86;

// Varje position i 25x9-kartan innehåller LED-index, eller -1 om positionen är tom.
static const int8_t LC_MAP[LC_W_ * LC_H_] = {
  -1,  3,  4,  5, -1, -1, -1, 24, 25, 26, -1, -1, -1, -1, -1, 47, 48, 49, -1, -1, -1, 68, 69, 70, -1,
   2, -1, -1, -1,  6, -1, 23, -1, -1, -1, 27, -1, -1, -1, 46, -1, -1, -1, 50, -1, 67, -1, -1, -1, 71,
   1, -1, -1, -1,  7, -1, 22, -1, -1, -1, 28, -1, -1, -1, 45, -1, -1, -1, 51, -1, 66, -1, -1, -1, 72,
   0, -1, -1, -1,  8, -1, 21, -1, -1, -1, 29, -1, 43, -1, 44, -1, -1, -1, 52, -1, 65, -1, -1, -1, 73,
  -1, 11, 10,  9, -1, -1, -1, 32, 31, 30, -1, -1, -1, -1, -1, 55, 54, 53, -1, -1, -1, 76, 75, 74, -1,
  12, -1, -1, -1, 20, -1, 33, -1, -1, -1, 41, -1, -1, -1, 56, -1, -1, -1, 64, -1, 77, -1, -1, -1, 85,
  13, -1, -1, -1, 19, -1, 34, -1, -1, -1, 40, -1, 42, -1, 57, -1, -1, -1, 63, -1, 78, -1, -1, -1, 84,
  14, -1, -1, -1, 18, -1, 35, -1, -1, -1, 39, -1, -1, -1, 58, -1, -1, -1, 62, -1, 79, -1, -1, -1, 83,
  -1, 15, 16, 17, -1, -1, -1, 36, 37, 38, -1, -1, -1, -1, -1, 59, 60, 61, -1, -1, -1, 80, 81, 82, -1
};

// bit 0..6 = standardiserade sju-segmentsbitar:
// A=övre, B=övre höger, C=nedre höger, D=nedre, E=nedre vänster,
// F=övre vänster, G=mitten.
static const uint8_t LC_DIGITS[10] = {
  0x3F, 0x06, 0x5B, 0x4F, 0x66,
  0x6D, 0x7D, 0x07, 0x7F, 0x6F
};
static const uint8_t LC_DASH = 0x40, LC_BLANK = 0x00;

// Ska rutan (x,y) lysa? sym = fyra siffersymboler, sep = kolonet tänt.
// Tre fysiska LED per segment delar samma logiska segmentstatus.
static inline bool lcCellLit(int x, int y, const uint8_t sym[4], bool sep) {
  if (x == 12) return sep && (y == 3 || y == 6);

  static const int start[4] = {0, 6, 14, 20};

  for (int d = 0; d < 4; d++) {
    int lx = x - start[d];
    if (lx < 0 || lx > 4) continue;

    int seg = -1;

    if (y == 0 && lx >= 1 && lx <= 3) {
      seg = 0; // A: översta horisontella
    } else if (lx == 4 && y >= 1 && y <= 3) {
      seg = 1; // B: övre höger
    } else if (lx == 4 && y >= 5 && y <= 7) {
      seg = 2; // C: nedre höger
    } else if (y == 8 && lx >= 1 && lx <= 3) {
      seg = 3; // D: nedersta horisontella
    } else if (lx == 0 && y >= 5 && y <= 7) {
      seg = 4; // E: nedre vänster
    } else if (lx == 0 && y >= 1 && y <= 3) {
      seg = 5; // F: övre vänster
    } else if (y == 4 && lx >= 1 && lx <= 3) {
      seg = 6; // G: mitten
    }

    return seg >= 0 && (sym[d] & (1 << seg));
  }

  return false;
}
