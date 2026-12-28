
  ///////////////////////////////////////////////////////////////////////////////////////////////
  //                                                                                           //
  //     AW93105 Touch library (.h) | Lume Firmware V1.0  |  LUME pen | Silkscreen Studio      //
  //                                                                                           //
  //     Author : Clément (https://github.com/silkscreen-studio)                               //
  //                                                                                           //
  //     AW93105 register configuration and DEFAULT table derived from publicly available      //
  //     Awinic EVT. Adapted to my needs.                                                      //
  //     Copyright © 2026 Clément (Silkscreen Studio)                                          //
  //     SPDX-License-Identifier: MIT                                                          //
  //                                                                                           //
  ///////////////////////////////////////////////////////////////////////////////////////////////
  
#ifndef AW93105_LUME_H
#define AW93105_LUME_H

#include <Arduino.h>
#include <Wire.h>

int32_t aw_diff(uint8_t ch);

extern uint8_t touchEvents;

extern bool dot_bottom;
extern bool dot_up;


void aw_set_threshold(int32_t th, uint8_t ch);

#define AW_ADDR       0x12
#define AW_NUM_CH     5

bool aw_begin(void);

bool aw_update(void);

void aw_update_DIFF(void);

uint8_t aw_channel(uint8_t ch);

uint8_t aw_mask(void);

bool aw_calibrate(void);

void printBIN_5B (uint8_t variable);

void onPress ();

void onRelease ();

void slideAnalyser();

uint32_t clear_interrupt ();

bool aw_sleep_ok ();

void aw_ultra_low_power ();

void aw_resume_active ();

#endif
