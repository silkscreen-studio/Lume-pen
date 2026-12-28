
  /////////////////////////////////////////////////////////////////////////////////////////////////
  //                                                                                             //
  // Charliexplexed display library (.cpp) | Lume Firmware V1.0  |  LUME pen | Silkscreen Studio //
  //                                                                                             //
  //      Author : Clément (https://github.com/silkscreen-studio)                                //
  //                                                                                             //
  //      Copyright © 2026 Clément (Silkscreen Studio)                                           //
  //      SPDX-License-Identifier: MIT                                                           //
  //                                                                                             //
  /////////////////////////////////////////////////////////////////////////////////////////////////

#include "DISPLAY_lume.h"

uint8_t displayCurrentStateMap [6] = {
  0b010001,
  0b001111,
  0b010110,
  0b001011,
  0b000000,
  0b011010
};

void initDisplay () {
  for (uint8_t pin = 0; pin < 6; pin ++)  {
    pinMode (displayPin [pin], INPUT);
  }
}

void updateDisplay () {
  for (uint8_t l = 0; l < 6; l++) {

    for (uint8_t c = 0; c < 6; c++) {
      if (l != c) {
        if ((displayCurrentStateMap [l] >> (5 - c)) & 0b000001) {

          pinMode (displayPin [c], OUTPUT);
          digitalWrite (displayPin[c], LOW);
        }
        // LOW if the correct bit in the array (row l, col c) is 1
      }
    }
    digitalWrite (displayPin[l], HIGH);
    pinMode (displayPin [l], OUTPUT);
    delay (FRAME_DELAY);

    for (uint8_t c = 0; c < 6; c++) {
      digitalWrite (displayPin[l], LOW);
      digitalWrite (displayPin[c], LOW);
      pinMode (displayPin[c], OUTPUT);
    }
    delayMicroseconds (5);

    for (uint8_t c = 0; c < 6; c++) {
      pinMode (displayPin[c], INPUT);
    }
  }
}

void displayNumber (uint16_t num) {     // ex 1023
  if (num > 9999) num = 9999;
  uint8_t u = num % 10;  // 3
  uint16_t rm = num / 10; // 102
  uint8_t d = rm % 10;   // 2
  rm = rm / 10;          // 10
  uint8_t c = rm % 10;   // 0
  uint8_t m = rm / 10;   // 1

  for (uint8_t b = 0; b < 6; b++) {
    displayCurrentStateMap [b] = pgm_read_byte(&digitsStateMap[0][m][b]) | pgm_read_byte(&digitsStateMap[1][c][b]) | pgm_read_byte(&digitsStateMap[2][d][b]) | pgm_read_byte(&digitsStateMap[3][u][b]);
    // merges all the digits into one displayable array
  }
}

void blankFirstDigit () {
  displayCurrentStateMap [1] = displayCurrentStateMap [1] & 0b011111;
  displayCurrentStateMap [2] = displayCurrentStateMap [2] & 0b011111;
  displayCurrentStateMap [3] = displayCurrentStateMap [3] & 0b011111;
  displayCurrentStateMap [4] = displayCurrentStateMap [4] & 0b001111;
  displayCurrentStateMap [5] = displayCurrentStateMap [5] & 0b001111;
}

void displayNoNumber () {
  static const uint8_t NoNumberLEDMap [] = {
    0b000000,
    0b000001,
    0b000100,
    0b001000,
    0b100000,
    0b000000
  };
  memcpy (displayCurrentStateMap, NoNumberLEDMap, sizeof (NoNumberLEDMap));
}


void LEDAnimation (uint16_t duration, const uint8_t *animationMap, uint8_t lengthByte) {
  for (uint8_t i = 0; i < lengthByte; i++) {
    for (uint8_t j = 0; j < 6; j++) {
      displayCurrentStateMap [j] = 0;
    }
    uint8_t animationByte = pgm_read_byte (&animationMap[i]);
    displayCurrentStateMap [((animationByte & 0xf0) >> 4) - 1] = (0b000001 << (6 - (animationByte & 0x0f)));
    uint32_t previousTime = millis ();
    while ((millis() - previousTime) <= (duration / lengthByte))  {
      updateDisplay ();
    }
  }
}

void clearDisplay () {
  for (uint8_t l = 0; l < 6; l++) {
    displayCurrentStateMap[l] = 0;
  }
}

void displayDots (bool d1, bool d2) {
  d1 ? displayCurrentStateMap[3] = displayCurrentStateMap[3] | 0b010000 : displayCurrentStateMap[3] = displayCurrentStateMap[3] & 0b101111; // add / remove the dot 1
  d2 ? displayCurrentStateMap[5] = displayCurrentStateMap[5] | 0b000100 : displayCurrentStateMap[5] = displayCurrentStateMap[5] & 0b111011; // add / remove the dot 2
}

void ledIndicator () {
  clearDisplay ();
  displayCurrentStateMap [4] = 0b000001;
}
