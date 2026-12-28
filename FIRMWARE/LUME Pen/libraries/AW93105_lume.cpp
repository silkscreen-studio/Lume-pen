
  ///////////////////////////////////////////////////////////////////////////////////////////////
  //                                                                                           //
  //     AW93105 Touch library (.cpp) | Lume Firmware V1.0  |  LUME pen | Silkscreen Studio    //
  //                                                                                           //
  //     Author : Clément (https://github.com/silkscreen-studio)                               //
  //                                                                                           //
  //     AW93105 register configuration and DEFAULT table derived from publicly available      //
  //     Awinic EVT. Adapted to my needs.                                                      //
  //     Copyright © 2026 Clément (Silkscreen Studio)                                          //
  //     SPDX-License-Identifier: MIT                                                          //
  //                                                                                           //
  ///////////////////////////////////////////////////////////////////////////////////////////////
 
#include "AW93105_lume.h"

#define AW_CHIP_ID     0xA961

#define REG_CHIP_ID    0xFF10
#define REG_HOSTCTRL2  0xFF0C
#define REG_SCANCTRL0  0x0000 
#define REG_STAT0      0x0090 
#define REG_CMD        0xF008 
#define REG_IRQSRC     0xF080

#define REG_DIFF_CH0   0x0240
#define REG_DIFF_CH1   0x0244
#define REG_DIFF_CH2   0x0248
#define REG_DIFF_CH3   0x024C
#define REG_DIFF_CH4   0x0250


uint8_t hour = 12;

bool dot_bottom = 0;
bool dot_up = 0;

static uint8_t ch_touchState = 0;   // bits 0-4, one per channel, set by aw_update()
static uint8_t ch_touchStateT1 = 0;
static uint8_t ch_touchStatePrev = 0;
static uint8_t ch_press = 0;
static uint8_t ch_release = 0;

uint8_t touchEvents = 0b00000000; // 1 bit per event. in order: Double press CMD / Hold CMD button / Left btn press / Right button press / Swipe L to R / Swipe R to L / double swipe / double press R /

static uint32_t ch_timestampCMDPress = 0;
static uint32_t last_release_CMD = 0;
static uint32_t last_release_R = 0;

typedef struct {
  uint8_t eventDirection;
  uint32_t duration;
  uint8_t state;
} event;

event slidingEvent = {0};

static const uint16_t DIFF_REGS[AW_NUM_CH] = {
  REG_DIFF_CH2, REG_DIFF_CH1, REG_DIFF_CH0, REG_DIFF_CH3, REG_DIFF_CH4
};
//static int32_t thresholds [5] = {170000000, 90000000, 110000000, 110000000, 80000000};   // tune the sensibility for each channel // Debug board (FR4)
  static int32_t thresholds [5] = {120000000, 35000000,  70000000,  70000000, 35000000};   // tune the sensibility for each channel // FPC Lume + PA12S


static bool aw_write(uint16_t reg, uint32_t val)
{
  Wire.beginTransmission(AW_ADDR);
  Wire.write((uint8_t)(reg >> 8));
  Wire.write((uint8_t)(reg & 0xFF));
  Wire.write((uint8_t)(val >> 24));
  Wire.write((uint8_t)(val >> 16));
  Wire.write((uint8_t)(val >>  8));
  Wire.write((uint8_t)(val      ));
  return Wire.endTransmission() == 0;
}

static bool aw_read(uint16_t reg, uint32_t &val)
{
  Wire.beginTransmission(AW_ADDR);
  Wire.write((uint8_t)(reg >> 8));
  Wire.write((uint8_t)(reg & 0xFF));
  if (Wire.endTransmission(true) != 0) return false;
  if (Wire.requestFrom(AW_ADDR, (uint8_t)4) < 4) return false;
  val  = (uint32_t)Wire.read() << 24;
  val |= (uint32_t)Wire.read() << 16;
  val |= (uint32_t)Wire.read() <<  8;
  val |= (uint32_t)Wire.read();
  return true;
}

struct RegEntry {
  uint16_t addr;
  uint32_t data;
};

static const RegEntry DEFAULTS[] PROGMEM = {
  { 0x0000, 0x00021F1F }, 
  { 0x0004, 0x03F0F00A }, 
  { 0x0008, 0x0017A13E },
  { 0x000C, 0x05000000 },
  { 0x0010, 0x00063ffd },
  { 0x0014, 0x00000009 },
  { 0x0018, 0xD81C8207 },
  { 0x001C, 0xFF000000 },
  { 0x0020, 0x00000000 },
  { 0x0024, 0x00063ff7 },
  { 0x0028, 0x00000009 },
  { 0x002C, 0xD81C8207 },
  { 0x0030, 0xFF000000 },
  { 0x0034, 0x00000000 },
  { 0x0038, 0x00063fdf },
  { 0x003C, 0x00000009 },
  { 0x0040, 0xD81C8207 },
  { 0x0044, 0xFF000000 },
  { 0x0048, 0x00000000 },
  { 0x004C, 0x00063f7f },
  { 0x0050, 0x00000009 },
  { 0x0054, 0xD81C8207 },
  { 0x0058, 0xFF000000 },
  { 0x005C, 0x00000000 },
  { 0x0060, 0x00063dff },
  { 0x0064, 0x00000009 },
  { 0x0068, 0xD81C8207 },
  { 0x006C, 0xFF000000 },
  { 0x0070, 0x00000000 },
  { 0x0074, 0x00050000 },
  { 0x0078, 0x00000009 },
  { 0x007C, 0xD81C8207 },
  { 0x0080, 0xFF000000 },
  { 0x0084, 0x00000000 },
  { 0x00A0, 0xE0400000 },
  { 0x00A4, 0x00000000 },
  { 0x00A8, 0x000008D2 },
  { 0x00AC, 0x00000000 },
  { 0x00B0, 0x00000000 },
  { 0x00B8, 0x000186A0 },
  { 0x00BC, 0x00000000 },
  { 0x00C0, 0x00000000 },
  { 0x00C4, 0x00000000 },
  { 0x00C8, 0x00000000 },
  { 0x00CC, 0x00000000 },
  { 0x00D0, 0x00000000 },
  { 0x00D4, 0x00000000 },
  { 0x00D8, 0x00000000 },
  { 0x00DC, 0xE0400000 },
  { 0x00E0, 0x00000000 },
  { 0x00E4, 0x000008D2 },
  { 0x00E8, 0x00000000 },
  { 0x00EC, 0x00000000 },
  { 0x00F4, 0x000186A0 },
  { 0x00F8, 0x00000000 },
  { 0x00FC, 0x00000000 },
  { 0x0100, 0x00000000 },
  { 0x0104, 0x00000000 },
  { 0x0108, 0x00000000 },
  { 0x010C, 0x00000000 },
  { 0x0110, 0x00000000 },
  { 0x0114, 0x00000000 },
  { 0x0118, 0xE0400000 },
  { 0x011C, 0x00000000 },
  { 0x0120, 0x000008D2 },
  { 0x0124, 0x00000000 },
  { 0x0128, 0x00000000 },
  { 0x0130, 0x000186A0 },
  { 0x0134, 0x00000000 },
  { 0x0138, 0x00000000 },
  { 0x013C, 0x00000000 },
  { 0x0140, 0x00000000 },
  { 0x0144, 0x00000000 },
  { 0x0148, 0x00000000 },
  { 0x014C, 0x00000000 },
  { 0x0150, 0x00000000 },
  { 0x0154, 0xE0400000 },
  { 0x0158, 0x00000000 },
  { 0x015C, 0x000008D2 },
  { 0x0160, 0x00000000 },
  { 0x0164, 0x00000000 },
  { 0x016C, 0x000186A0 },
  { 0x0170, 0x00000000 },
  { 0x0174, 0x00000000 },
  { 0x0178, 0x00000000 },
  { 0x017C, 0x00000000 },
  { 0x0180, 0x00000000 },
  { 0x0184, 0x00000000 },
  { 0x0188, 0x00000000 },
  { 0x018C, 0x00000000 },
  { 0x0190, 0xE0400000 },
  { 0x0194, 0x00000000 },
  { 0x0198, 0x000008D2 },
  { 0x019C, 0x00000000 },
  { 0x01A0, 0x00000000 },
  { 0x01A8, 0x000186A0 },
  { 0x01AC, 0x00000000 },
  { 0x01B0, 0x00000000 },
  { 0x01B4, 0x00000000 },
  { 0x01B8, 0x00000000 },
  { 0x01BC, 0x00000000 },
  { 0x01C0, 0x00000000 },
  { 0x01C4, 0x00000000 },
  { 0x01C8, 0x00000000 },
  { 0x01CC, 0xE0400000 },
  { 0x01D0, 0x00000000 },
  { 0x01D4, 0x000008D2 },
  { 0x01D8, 0x00000000 },
  { 0x01DC, 0x00000000 },
  { 0x01E4, 0x00000000 },
  { 0x01E8, 0x00000000 },
  { 0x01EC, 0x00000000 },
  { 0x01F0, 0x00000000 },
  { 0x01F4, 0x00000000 },
  { 0x01F8, 0x00000000 },
  { 0x01FC, 0x00000000 },
  { 0x0200, 0x00000000 },
  { 0x0204, 0x00000000 },
  { 0x0208, 0x00000005 },
  { 0x020C, 0x00000005 },
  { 0x41FC, 0x00000000 },
  { 0x4400, 0x00000000 },
  { 0x4410, 0x00000000 },
  { 0x4420, 0x00000000 },
  { 0x4430, 0x00000000 },
  { 0x4440, 0x00000000 },
  { 0x4450, 0x00000000 },
  { 0x4460, 0x00000000 },
  { 0x4470, 0x00000000 },
  { 0xF084, 0x00000006 }, // HOSTIRQEN: proximity interrupt enabled
  { 0xF800, 0x00000000 },
  { 0xF804, 0x00004C00 },
  { 0xF8C0, 0x00000000 },
  { 0xF8D0, 0x00000000 },
  { 0xF8D4, 0x00000000 },
  { 0xFF00, 0x00000301 },
  { 0xFF0C, 0x01000000 },
  { 0xFFE0, 0x00000000 },
  { 0xFFF0, 0x00000000 },
  { 0xFFF4, 0x00004011 },
  { 0xFFF8, 0x00000000 },
  { 0xFFFC, 0x00000000 },
  { 0x009C, 0x3F3F3F3F },
  { 0xF008, 0x00000001 },
};

static const uint16_t DEFAULTS_LEN =
  (uint16_t)(sizeof(DEFAULTS) / sizeof(DEFAULTS[0]));

bool aw_begin(void)
{
  // Verify the chip ID
  bool found = false;
  for (uint8_t i = 0; i < 5 && !found; i++) {
    uint32_t id = 0;
    if (aw_read(REG_CHIP_ID, id) && (uint16_t)(id >> 16) == AW_CHIP_ID) {
      found = true;
    } else {
      delay(10);
    }
  }
  if (!found) return false;

  // Software reset
  if (!aw_write(REG_HOSTCTRL2, 0x00000000)) return false;
  delay(20);

  // Load the default register table
  for (uint16_t i = 0; i < DEFAULTS_LEN; i++) {
    uint16_t a = pgm_read_word(&DEFAULTS[i].addr);
    uint32_t d = pgm_read_dword(&DEFAULTS[i].data);
    if (!aw_write(a, d)) return false;
  }
  return true;
}

bool aw_calibrate(void)
{
  uint32_t scanctrl0 = 0;
  if (!aw_read(REG_SCANCTRL0, scanctrl0)) return false;

  uint32_t mask  = ~(0x3FUL << 8);
  uint32_t value = (scanctrl0 & 0x3F) << 8;
  if (!aw_write(REG_SCANCTRL0, (scanctrl0 & mask) | value)) return false;

  delay(100);  // let calibration settle
  return true;
}

bool aw_update(void)
{
  uint32_t stat = 0;
  if (!aw_read(REG_STAT0, stat)) return false;
  ch_touchState = (uint8_t)((stat >> 24) & 0x1F);   // touch flags = bits 24-28
  return true;
}

void aw_update_DIFF(void)
{
  ch_touchState = 0;
  for (uint8_t ch = 0; ch < AW_NUM_CH; ch++) {
    uint32_t raw = 0;
    if (!aw_read(DIFF_REGS[ch], raw)) return;
    int32_t diff = (int32_t)raw;   // register holds a signed value
    if (diff > thresholds[ch]) {
      ch_touchState |= (1 << ch);
    }
  }

  dot_bottom = ch_touchState & 0b00001;

  ch_press = ch_touchState & ~ch_touchStatePrev;
  ch_release = ~ch_touchState & ch_touchStatePrev;

  onPress();
  onRelease();

  if ((ch_touchState & 0b00001) && (millis() - ch_timestampCMDPress >= 3000)) {
    // the user pressed the CMD btn long enough
    dot_up = 1;
  }

  slideAnalyser();

  ch_touchStatePrev = ch_touchState;
}

void printBIN_5B (uint8_t variable) {
  ////Serial.print (" 0b");
  //Serial.print ((variable >> 4) & 0b00001);
  //Serial.print ((variable >> 3) & 0b00001);
  //Serial.print ((variable >> 2) & 0b00001);
  //Serial.print ((variable >> 1) & 0b00001);
  //Serial.print (variable & 0b00001);
}

void onPress () {
  uint32_t now = millis();
  if (ch_press & 0b00001) {
    ch_timestampCMDPress = now;
    dot_up = 0;
  }

  if (((ch_press >> 1) & 0b00001) && (slidingEvent.eventDirection == 0)) {
    slidingEvent.eventDirection = 1; // 1: R -> L
    slidingEvent.duration = millis ();
    slidingEvent.state = 1;
    ch_touchStateT1 = ch_touchState;
  }

  if (((ch_press >> 4) & 0b00001) && (slidingEvent.eventDirection == 0)) {
    slidingEvent.eventDirection = 2; // 1: L -> R
    slidingEvent.duration = millis ();
    slidingEvent.state = 4;
    ch_touchStateT1 = ch_touchState;
  }
}

void onRelease () {
  uint32_t now = millis();
  if (ch_release & 0b00001) {
    dot_up = 0;
    uint32_t pressDuration = now - ch_timestampCMDPress;
    if (pressDuration >= 3000) {
      //Serial.print ("CMD btn long press ");
      touchEvents |= 0b01000000;
    }
    else if (millis() - last_release_CMD < 400) {
      touchEvents |= 0b10000000;
    }
    ch_timestampCMDPress = 0;
    last_release_CMD = millis();
  }

  if (ch_release & 0b00010) {
    if (millis() - last_release_R <= 400) {
      touchEvents |= 0b00000001;
    }
    last_release_R = millis();
  }

  static uint32_t stopSlideSince = 0;
  static bool stopSlide = false;

  if (slidingEvent.eventDirection != 0 && (ch_touchState & 0b11110) == 0) {
    if (!stopSlide) {
      stopSlide = true;  // first empty update: start the clock
      stopSlideSince = millis();
    }
    if (millis() - stopSlideSince >= 60) {
      if (slidingEvent.eventDirection == 2 && slidingEvent.state == 20) {
        //Serial.println("SWIPE L -> R REPORTED");
        touchEvents |= 0b00000100;
        slidingEvent.eventDirection = 0;
        slidingEvent.state = 0;
      }
      else if (slidingEvent.eventDirection == 1 && slidingEvent.state == 50) {
        //Serial.println("DOUBLE SWIPE REPORTED");
        touchEvents |= 0b00000010;
        slidingEvent.eventDirection = 0;
        slidingEvent.state = 0;
      }
      else if (slidingEvent.eventDirection == 1 && slidingEvent.state == 40) {
        //Serial.println("SWIPE R -> L REPORTED");
        touchEvents |= 0b00001000;
        slidingEvent.eventDirection = 0;
        slidingEvent.state = 0;
      }
      stopSlide = false;
    }
  }
  else {
    stopSlide = false;
  }
}

void slideAnalyser () {
  if (slidingEvent.eventDirection == 1) {
    if (millis() - slidingEvent.duration >= 400) {   // slide abort
      slidingEvent.eventDirection = 0;
      if ((slidingEvent.state <= 2) && ((ch_touchStateT1 & 0b11010) == 0b00010)) {
        //Serial.println (" LEFT button press");
        touchEvents |= 0b00100000;
        hour++; // remove that, just for testing purposes
        ch_touchStateT1 = 0b00000;
      }
      return;
    }
    if (slidingEvent.state == 1) {
      if ((ch_touchState >> 2) & 0b00001) {
        slidingEvent.state = 2;
        slidingEvent.duration = millis();
      }
    }

    if (slidingEvent.state == 2) {
      if (((ch_touchState >> 3) & 0b00001) && !((ch_touchState >> 1) & 0b00001)) {
        slidingEvent.state = 3;
        slidingEvent.duration = millis();
      }
    }
    if (slidingEvent.state == 3) {
      if (((ch_touchState >> 4) & 0b00001) && !((ch_touchState >> 2) & 0b00001) && !((ch_touchState >> 1) & 0b00001)) {
        slidingEvent.state = 40;
        slidingEvent.duration = millis();
      }
    }
    if (slidingEvent.state == 40) {
      if (((ch_touchState >> 2) & 0b00001) && !((ch_touchState >> 4) & 0b00001)) {
        slidingEvent.state = 41;
        slidingEvent.duration = millis();
      }
    }
    if (slidingEvent.state == 41) {
      if (((ch_touchState >> 1) & 0b00001) && !((ch_touchState >> 4) & 0b00001) && !((ch_touchState >> 3) & 0b00001)) {
        slidingEvent.state = 50;
        slidingEvent.duration = millis();
      }
    }
  }

  if (slidingEvent.eventDirection == 2) {
    if (millis() - slidingEvent.duration >= 400) {   // slide abort
      slidingEvent.eventDirection = 0;
      if ((slidingEvent.state == 4 || slidingEvent.state == 5) && ((ch_touchStateT1 & 0b10110) == 0b10000)) {
        touchEvents |= 0b00010000;
        //Serial.println (" RIGHT button press");
        ch_touchStateT1 = 0b00000;
      }
      return;
    }
    if (slidingEvent.state == 4) {
      if ((ch_touchState >> 3) & 0b00001) {
        slidingEvent.state = 5;
        slidingEvent.duration = millis();
      }
    }

    if (slidingEvent.state == 5) {
      if (((ch_touchState >> 2) & 0b00001) && !((ch_touchState >> 4) & 0b00001)) {
        slidingEvent.state = 6;
        slidingEvent.duration = millis();
      }
    }
    if (slidingEvent.state == 6) {
      if (((ch_touchState >> 1) & 0b00001) && !((ch_touchState >> 4) & 0b00001) && !((ch_touchState >> 3) & 0b00001)) {
        slidingEvent.state = 20;
        slidingEvent.duration = millis();
      }
    }
  }
}

int32_t aw_diff(uint8_t ch)
{
  if (ch >= AW_NUM_CH) return 0;
  uint32_t raw = 0;
  if (!aw_read(DIFF_REGS[ch], raw)) return 0;
  return (int32_t)raw;
}

void aw_set_threshold(int32_t th, uint8_t ch)
{
  thresholds [ch] = th;
}

uint8_t aw_channel(uint8_t ch)
{
  if (ch >= AW_NUM_CH) return 0;
  return (ch_touchState >> ch) & 0x01;
}

uint8_t aw_mask(void)
{
  return ch_touchState;
}

uint32_t clear_interrupt () {
  uint32_t data = 0;
  aw_read(REG_IRQSRC, data);
  return data;
}

bool aw_sleep_ok () {
  last_release_R = 0;
  last_release_CMD = 0;
  return !ch_touchState && !slidingEvent.eventDirection;
}

void aw_ultra_low_power () { 
  aw_write (REG_SCANCTRL0, 0x00071F04);
}

void aw_resume_active () {
  aw_write (REG_SCANCTRL0, 0x00021F1F);
}
