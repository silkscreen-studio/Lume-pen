
  /////////////////////////////////////////////////////////////////////////////////////////////////
  //                                                                                             //
  //  Charliexplexed display library (.h) | Lume Firmware V1.0  |  LUME pen | Silkscreen Studio  //
  //                                                                                             //
  //      Author : Clément (https://github.com/silkscreen-studio)                                //
  //                                                                                             //
  //      Copyright © 2026 Clément (Silkscreen Studio)                                           //
  //      SPDX-License-Identifier: MIT                                                           //
  //                                                                                             //
  /////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef DISPLAY_LUME_H
#define DISPLAY_LUME_H

#include <Arduino.h>

#define FRAME_DELAY 1

const uint8_t digitsStateMap [4][10][6] PROGMEM = {
  {
    { //digit 1 (far left), number 0
      0b000000,
      0b100000,
      0b100000,
      0b100000,
      0b010000,
      0b110000
    },
    { //digit 1 (far left), number 1
      0b000000,
      0b000000,
      0b000000,
      0b000000,
      0b010000,
      0b010000
    },
    { //digit 1 (far left), number 2
      0b000000,
      0b100000,
      0b000000,
      0b100000,
      0b110000,
      0b100000
    },
    { //digit 1 (far left), number 3
      0b000000,
      0b100000,
      0b000000,
      0b000000,
      0b110000,
      0b110000
    },
    { //digit 1 (far left), number 4
      0b000000,
      0b000000,
      0b100000,
      0b000000,
      0b110000,
      0b010000
    },
    { //digit 1 (far left), number 5
      0b000000,
      0b100000,
      0b100000,
      0b000000,
      0b100000,
      0b110000
    },
    { //digit 1 (far left), number 6
      0b000000,
      0b100000,
      0b100000,
      0b100000,
      0b100000,
      0b110000
    },
    { //digit 1 (far left), number 7
      0b000000,
      0b100000,
      0b000000,
      0b000000,
      0b010000,
      0b010000
    },
    { //digit 1 (far left), number 8
      0b000000,
      0b100000,
      0b100000,
      0b100000,
      0b110000,
      0b110000
    },
    { //digit 1 (far left), number 9
      0b000000,
      0b100000,
      0b100000,
      0b000000,
      0b110000,
      0b110000
    }
  },

  {
    { //digit 2 (middle left), number 0
      0b011000,
      0b001000,
      0b010000,
      0b000000,
      0b001000,
      0b001000
    },
    { //digit 2 (middle left), number 1
      0b011000,
      0b000000,
      0b000000,
      0b000000,
      0b000000,
      0b000000
    },
    { //digit 2 (middle left), number 2
      0b010000,
      0b001000,
      0b010000,
      0b001000,
      0b000000,
      0b001000
    },
    { //digit 2 (middle left), number 3
      0b011000,
      0b001000,
      0b010000,
      0b001000,
      0b000000,
      0b000000
    },
    { //digit 2 (middle left), number 4
      0b011000,
      0b000000,
      0b000000,
      0b001000,
      0b001000,
      0b000000
    },
    { //digit 2 (middle left), number 5
      0b001000,
      0b001000,
      0b010000,
      0b001000,
      0b001000,
      0b000000
    },
    { //digit 2 (middle left), number 6
      0b001000,
      0b001000,
      0b010000,
      0b001000,
      0b001000,
      0b001000
    },
    { //digit 2 (middle left), number 7
      0b011000,
      0b000000,
      0b010000,
      0b000000,
      0b000000,
      0b000000
    },
    { //digit 2 (middle left), number 8
      0b011000,
      0b001000,
      0b010000,
      0b001000,
      0b001000,
      0b001000
    },
    { //digit 2 (middle left), number 9
      0b011000,
      0b001000,
      0b010000,
      0b001000,
      0b001000,
      0b000000
    }
  },

  {
    { //digit 3 (middle right), number 0
      0b000100,
      0b000100,
      0b000010,
      0b000010,
      0b000100,
      0b000010
    },
    { //digit 3 (middle right), number 1
      0b000000,
      0b000100,
      0b000010,
      0b000000,
      0b000000,
      0b000000
    },
    { //digit 3 (middle right), number 2
      0b000100,
      0b000000,
      0b000110,
      0b000010,
      0b000000,
      0b000010
    },
    { //digit 3 (middle right), number 3
      0b000000,
      0b000100,
      0b000110,
      0b000010,
      0b000000,
      0b000010
    },
    { //digit 3 (middle right), number 4
      0b000000,
      0b000100,
      0b000110,
      0b000000,
      0b000100,
      0b000000
    },
    { //digit 3 (middle right), number 5
      0b000000,
      0b000100,
      0b000100,
      0b000010,
      0b000100,
      0b000010
    },
    { //digit 3 (middle right), number 6
      0b000100,
      0b000100,
      0b000100,
      0b000010,
      0b000100,
      0b000010
    },
    { //digit 3 (middle right), number 7
      0b000000,
      0b000100,
      0b000010,
      0b000010,
      0b000000,
      0b000000
    },
    { //digit 3 (middle right), number 8
      0b000100,
      0b000100,
      0b000110,
      0b000010,
      0b000100,
      0b000010
    },
    { //digit 3 (middle right), number 9
      0b000000,
      0b000100,
      0b000110,
      0b000010,
      0b000100,
      0b000010
    }
  },

  {
    { //digit 4 (far right), number 0
      0b000011,
      0b000010,
      0b000001,
      0b000001,
      0b000001,
      0b000000
    },
    { //digit 4 (far right), number 1
      0b000001,
      0b000000,
      0b000000,
      0b000001,
      0b000000,
      0b000000
    },
    { //digit 4 (far right), number 2
      0b000011,
      0b000001,
      0b000001,
      0b000000,
      0b000001,
      0b000000
    },
    { //digit 4 (far right), number 3
      0b000011,
      0b000001,
      0b000000,
      0b000001,
      0b000001,
      0b000000
    },
    { //digit 4 (far right), number 4
      0b000001,
      0b000011,
      0b000000,
      0b000001,
      0b000000,
      0b000000
    },
    { //digit 4 (far right), number 5
      0b000010,
      0b000011,
      0b000000,
      0b000001,
      0b000001,
      0b000000
    },
    { //digit 4 (far right), number 6
      0b000010,
      0b000011,
      0b000001,
      0b000001,
      0b000001,
      0b000000
    },
    { //digit 4 (far right), number 7
      0b000011,
      0b000000,
      0b000000,
      0b000001,
      0b000000,
      0b000000
    },
    { //digit 4 (far right), number 8
      0b000011,
      0b000011,
      0b000001,
      0b000001,
      0b000001,
      0b000000
    },
    { //digit 4 (far right), number 9
      0b000011,
      0b000011,
      0b000000,
      0b000001,
      0b000001,
      0b000000
    }
  }
};

const uint8_t rollingAnimationMap [12] PROGMEM = {    // upper bits L, lower bits C
  0x65, 0x56,  0x46, 0x16, 0x15, 0x45, 0x32, 0x21, 0x31, 0x41, 0x61, 0x23
};

const uint8_t linearAnimationMap [16] PROGMEM = {    // upper bits L, lower bits C
  0x31, 0x41, 0x52, 0x62, 0x53, 0x63, 0x12, 0x13, 0x54, 0x14, 0x35, 0x24, 0x25, 0x36, 0x16, 0x46
};


static const uint8_t displayPin [6] = {PIN_PA6, PIN_PB5, PIN_PB4, PIN_PA7, PIN_PA5, PIN_PA4};

void initDisplay ();

void updateDisplay ();

void displayNumber (uint16_t num);

void blankFirstDigit ();

void displayNoNumber ();

void LEDAnimation (uint16_t duration, const uint8_t *animationMap, uint8_t lengthByte);

void clearDisplay ();

void displayDots (bool d1, bool d2);

void ledIndicator ();

void breakLoopAnimation ();

#endif
