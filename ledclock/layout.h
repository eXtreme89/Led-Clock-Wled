// Fysisk LED-layout för ledclock-kortet (17x7, 58 LED, -1 = ingen LED).
// Ren C++ utan WLED-beroenden.
#pragma once
#include <stdint.h>

static const int LC_W_ = 17, LC_H_ = 7;

static const int8_t LC_MAP[LC_W_ * LC_H_] = {
  -1, 6, 7,-1,  -1,20,21,-1,  -1,  -1,36,37,-1,  -1,50,51,-1,
   5,-1,-1, 8,  19,-1,-1,22,  -1,  35,-1,-1,38,  49,-1,-1,52,
   4,-1,-1, 9,  18,-1,-1,23,  29,  34,-1,-1,39,  48,-1,-1,53,
  -1,11,10,-1,  -1,25,24,-1,  -1,  -1,41,40,-1,  -1,55,54,-1,
   3,-1,-1,12,  17,-1,-1,26,  28,  33,-1,-1,42,  47,-1,-1,56,
   2,-1,-1,13,  16,-1,-1,27,  -1,  32,-1,-1,43,  46,-1,-1,57,
  -1, 1, 0,-1,  -1,15,14,-1,  -1,  -1,31,30,-1,  -1,45,44,-1
};

// bit 0..6 = segment A..G
static const uint8_t LC_DIGITS[10] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
static const uint8_t LC_DASH = 0x40, LC_BLANK = 0x00;

// Ska rutan (x,y) lysa? sym = fyra siffersymboler, sep = kolonet tänt.
static inline bool lcCellLit(int x, int y, const uint8_t sym[4], bool sep) {
  if (x == 8) return sep && (y == 2 || y == 4);
  static const int start[4] = {0, 4, 9, 13};
  for (int d = 0; d < 4; d++) {
    int lx = x - start[d];
    if (lx < 0 || lx > 3) continue;
    int seg = -1;
    bool inner = (lx == 1 || lx == 2);
    if (inner) {
      if (y == 0) seg = 0; else if (y == 3) seg = 6; else if (y == 6) seg = 3;
    } else if (y != 0 && y != 3 && y != 6) {
      if (lx == 0) seg = (y < 3) ? 5 : 4;
      else         seg = (y < 3) ? 1 : 2;
    }
    return seg >= 0 && (sym[d] & (1 << seg));
  }
  return false;
}
