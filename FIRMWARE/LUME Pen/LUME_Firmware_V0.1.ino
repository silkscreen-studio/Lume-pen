
  ///////////////////////////////////////////////////////////////////////////////////////////////
  //                                                                                           //
  //    Lume Firmware V1.0  |  LUME pen | Silkscreen Studio                                    //
  //                                                                                           //
  //    A writing pen with a built-in clock and Pomodoro timer on a mini segmented display     //
  //                                                                                           //
  //    Controls :                                                                             //
  //        * Swipe L → R             Show time                                                //
  //        * Swipe R → L             Show Pomodoro Time left                                  //
  //        * Double swipe            Pomodoro set up / cancel                                 //
  //            (R → L then L → R)                                                             //
  //        * Double tap R            Show battery voltage                                     //
  //        * Hold CMD (> 3s)         Set time                                                 //
  //        * Double tap CMD          hibernate (hold CMD to go back to active                 //
  //                                                                                           //
  //     Author : Clément (https://github.com/silkscreen-studio)                               //
  //                                                                                           //
  //     Copyright © 2026 Clément (Silkscreen Studio)                                          //
  //     SPDX-License-Identifier: MIT                                                          //
  //                                                                                           //
  ///////////////////////////////////////////////////////////////////////////////////////////////

#include "AW93105_lume.h"
#include "RX8111_lume.h"
#include "DISPLAY_lume.h"
#include <avr/sleep.h>

#define BAT_SENSE PIN_PA2
#define AW_NINT PIN_PB2

#define POM_BREAK_DURATION 300UL // 5min

bool pomodoro = 0;
RTCTime PomTimer;
RTCTime PomStart;
uint32_t PomStart_insec;
uint32_t PomTimer_insec;
uint8_t N = 0;
uint8_t PomPhase = 0;
bool low_bat = false;

volatile bool touchWake = false;
volatile bool PIT_Tick = false;
bool pomodoroSessionElapsed = false;


ISR (PORTB_PORT_vect) {
  if (PORTB.INTFLAGS & PIN2_bm) {
    PORTB.INTFLAGS = PIN2_bm;
    touchWake = true;
  }
}

ISR (RTC_PIT_vect) {
  RTC.PITINTFLAGS = RTC_PI_bm;
  PIT_Tick = true;
}

void disableTouchInterrupt () {
  PORTB.PIN2CTRL = PORT_ISC_INTDISABLE_gc;
  PORTB.INTFLAGS = PIN2_bm;
}

void enableTouchInterrupt () {
  PORTB.INTFLAGS = PIN2_bm;
  PORTB.PIN2CTRL = PORT_ISC_BOTHEDGES_gc;
}

void setup() {

  analogReference(INTERNAL2V5);
  pinMode (AW_NINT, INPUT);
  pinMode (BAT_SENSE, INPUT);
  disableTouchInterrupt ();

  Wire.begin();
  Wire.setClock(100000UL);

  //Serial.swap(1);
  //Serial.begin(115200, SERIAL_TX_ONLY);
  initDisplay();
  delay(100);
  initLume();
  //Serial.println("Ready!");
  if (!rx8111_init()) {
    RTCTime t;
    t.second = 0;
    t.minute = 25;
    t.hour = 23;
    t.day = 1;
    t.month = 10;
    t.year = 26;
    rx8111_setTime (t);
  }
  delay (2000);

  RTCTime t;
  rx8111_getTime (t);

  set_sleep_mode (SLEEP_MODE_PWR_DOWN);
  sleep_enable ();

  while (RTC.PITSTATUS & RTC_CTRLBUSY_bm);
  RTC.CLKSEL = RTC_CLKSEL_INT32K_gc;
  RTC.PITCTRLA = RTC_PERIOD_CYC32768_gc | RTC_PITEN_bm;

  ledIndicator ();
  holdDisplay (800, 0);
}

void loop() {

START :

  float vbat = readVoltage (5);
  if (vbat <= 3.3f) low_bat = true;     // low battery level
  if (vbat >= 3.4f) low_bat = false;    // no longer low battery level  (100mV hysteresis)

  if (low_bat) {
    pomodoro = 0;
    pomodoroSessionElapsed = false;
    ledIndicator ();
    holdDisplay (800, 0);
    touchEvents = 0b00000000;
    sleep_MCU ();
    goto START;
  }

  if (pomodoroSessionElapsed) {
    pomodoroSessionElapsed = false;

    if (PomPhase <= 2) {
      pomodoro = 0;
      blinkDisplay ();
    }
    else {
      PomPhase--;
      if (PomPhase & 0b1) PomTimer_insec = POM_BREAK_DURATION;
      else PomTimer_insec = PomTimer.second + PomTimer.minute * 60 + PomTimer.hour * 3600UL;
      rx8111_getTime (PomStart);
      PomStart_insec = PomStart.second + PomStart.minute * 60 + PomStart.hour * 3600UL;
    }
    touchEvents = 0b00000000;
  }

  uint32_t awake_time = millis();
  clearDisplay();
  while (millis() - awake_time <= 3000) {

    aw_update_DIFF();

    if (dot_bottom || dot_up) {
      clearDisplay();
      displayDots (dot_up, dot_bottom);
      updateDisplay();
    }

    //        touchEvents |= 0b00010000; // 1 bit per event. in order: Double press CMD / Hold CMD button / Left btn press / Right button press / Swipe R to L / Swipe L to R / double swipe / Double press R /

    if ((touchEvents >> 2) & 0b00000001) {   // swipe L -> R [1] // Display time for 3 sec
      touchEvents &= 0b11111011;
      RTCTime t;
      rx8111_getTime (t);
      uint16_t displayableTime = t.hour * 100 + t.minute;
      for (uint8_t i = 0; i < 3; i++) {
        displayNumber (displayableTime);
        displayDots (1, 1);
        if (!holdDisplay (500, 1)) return;
        displayNumber (displayableTime);
        displayDots (0, 0);
        if (!holdDisplay (500, 1)) return;
      }
      awake_time = millis();
    }

    if (touchEvents & 0b00000001) {   // double press Right // Display VBAT for 3 sec
      touchEvents &= 0b11111110;
      delay (100);
      uint16_t displayableVoltage = readVoltage (20) * 100;
      displayNumber (displayableVoltage);
      blankFirstDigit ();
      displayDots (0, 1);
      if (!holdDisplay (2000, 1)) return;
      displayDots (0, 0);
      awake_time = millis();
    }

    if ((touchEvents >> 3) & 0b00000001) {   // swipe R -> L [1] // Display Pomodoro for 3 sec
      touchEvents &= 0b11110111;
      if (!pomodoro) {
        displayNoNumber ();
        if (!holdDisplay (2000, 1)) return;    // displays "-- --" if the pomodoro isn't set up
      }
      else {
        for (uint8_t i = 0; i < 3; i++) {             // displays the time remaining with a dot animation
          displayPomRemaining ();
          displayDots (1, 0);
          if (!holdDisplay (500, 1)) return;
          displayPomRemaining ();
          displayDots (0, 1);
          if (!holdDisplay (500, 1)) return;
        }
        displayDots (0, 0);
      }
      awake_time = millis();
    }

    if ((touchEvents >> 1) & 0b00000001) {  // double swipe (swipe R -> L then swipe L -> R) [2]   // Pomodoro Mode Settings
      touchEvents &= 0b11111101;
      if (pomodoro) {
        displayNoNumber ();
        pomodoro = 0;
        N = 0;
        PomPhase = 0;
        holdDisplay (1500, 1);   // displays "-- --" to abort the pomodoro
        return;
      }
      LEDAnimation (800, rollingAnimationMap, 12);
      PomTimer.minute = 25;
      uint16_t displayablePomTimer = PomTimer.hour * 100 + PomTimer.minute;
      uint32_t timeout1Previous = millis ();
      while ((millis() - timeout1Previous) <= 10000)  {
        // quit after 10s if the user is inactive

        displayNumber (displayablePomTimer);
        displayDots (1, 1);

        updateDisplay ();
        aw_update_DIFF();

        if ((touchEvents >> 5) & 0b00000001) {  // min -= 5
          touchEvents &= 0b11011111;
          if (PomTimer.minute <= 0) {
            if (PomTimer.hour <= 0) {
              PomTimer.hour = 0;
              PomTimer.minute = 0;
            }
            else {
              PomTimer.hour -= 1;
              PomTimer.minute = 55;
            }
          }
          else {
            PomTimer.minute -= 5;
          }
          displayablePomTimer = PomTimer.hour * 100 + PomTimer.minute;
          timeout1Previous = millis ();
        }

        if ((touchEvents >> 4) & 0b00000001) {  // min += 5
          touchEvents &= 0b11101111;
          if (PomTimer.minute >= 55) {
            if (PomTimer.hour >= 23) {
              PomTimer.hour = 0;
            }
            else {
              PomTimer.hour += 1;
            }
            PomTimer.minute = 0;
          }
          else {
            PomTimer.minute += 5;
          }
          displayablePomTimer = PomTimer.hour * 100 + PomTimer.minute;
          timeout1Previous = millis ();
        }

        if ((touchEvents >> 1) & 0b00000001) {      // Validated, duration set, next number of pomodoro sessions settings.
          touchEvents &= 0b11111101;
          clearDisplay();
          LEDAnimation (800, rollingAnimationMap, 12);

          uint32_t timeout2Previous = millis ();
          N = 1;
          while ((millis() - timeout2Previous) <= 10000)  {
            displayNumber (N);
            updateDisplay ();
            aw_update_DIFF();
            if ((touchEvents >> 5) & 0b00000001) {  // N --
              touchEvents &= 0b11011111;
              if (N <= 1) {
                N = 1;
              }
              else {
                N -- ;
              }
              displayNumber (N);
              timeout2Previous = millis ();
            }

            if ((touchEvents >> 4) & 0b00000001) {  // N ++
              touchEvents &= 0b11101111;
              if (N >=  5) {
                N = 5;
              }
              else {
                N ++ ;
              }
              displayNumber (N);
              timeout2Previous = millis ();
            }

            if ((touchEvents >> 1) & 0b00000001) {  // Validated, N number of sessions set, Quit setup
              touchEvents &= 0b11111101;
              pomodoro = 1;
              goto END_POMODORO_SETUP;
            }
          }
        }

      }
      pomodoro = 0;

END_POMODORO_SETUP :
      rx8111_getTime (PomStart);
      PomStart_insec = PomStart.second + PomStart.minute * 60 + PomStart.hour * 3600UL;
      PomTimer_insec = PomTimer.second + PomTimer.minute * 60 + PomTimer.hour * 3600UL;
      LEDAnimation (800, rollingAnimationMap, 12);
      PomPhase = 2 * N;

      touchEvents = 0b00000000;
      awake_time = millis();
    }

    if ((touchEvents >> 6) & 0b00000001) { // Hold CMD button for > 5 sec [4]
      touchEvents = 0b00000000;
      LEDAnimation (1200, rollingAnimationMap, 12);
      RTCTime t;
      rx8111_getTime (t);
      uint16_t displayableTime = t.hour * 100 + t.minute;
      uint32_t timeout3Previous = millis ();
      while ((millis() - timeout3Previous) <= 4000)  {
        // quit after 4s if the user is inactive

        displayNumber (displayableTime);
        displayDots (1, 1);
        updateDisplay ();
        aw_update_DIFF();

        if ((touchEvents >> 5) & 0b00000001) {
          touchEvents &= 0b11011111;
          if (t.hour >= 23) {
            t.hour = 0;
          }
          else {
            t.hour++ ;
          }
          displayableTime = t.hour * 100 + t.minute;
          timeout3Previous = millis ();   // resets the 4s timer
        }

        if ((touchEvents >> 4) & 0b00000001) {
          touchEvents &= 0b11101111;
          if (t.minute >= 59) {
            t.minute = 0;
          }
          else {
            t.minute++ ;
          }
          displayableTime = t.hour * 100 + t.minute;
          timeout3Previous = millis ();
        }
      }
      rx8111_setTime (t);
      touchEvents = 0b00000000;
      awake_time = millis();
    }

    if ((touchEvents >> 7) & 0b00000001) {   // double press CMD // hibernate
      touchEvents &= 0b01111111;
      LEDAnimation (800, linearAnimationMap, 16);
      aw_ultra_low_power ();
      sleep_MCU ();
      aw_resume_active ();
      LEDAnimation (800, linearAnimationMap, 16);
      goto START;
      //}
    }

    if (pomodoro && (PomPhase & 0b1)) {
      if (millis () % 1000 < 700) {
        displayPomRemaining ();
        blankFirstDigit (); 
        displayDots (1, 1);
      }
      else clearDisplay ();
      updateDisplay ();
      if (checkPomodoroElapsed ()) return;
    }
    else delay (5);
  }

  if (aw_sleep_ok () && !(pomodoro && (PomPhase & 0b1))) { // stays awake if inside a 5min pomodoro break
    sleep_MCU ();
  }
}

void sleep_MCU () {
  clearDisplay ();
  attiny_prepareSleep();
  clear_interrupt ();
  touchWake = false;
  enableTouchInterrupt ();

  if (pomodoro) {
    RTC.PITINTFLAGS = RTC_PI_bm;
    RTC.PITINTCTRL = RTC_PI_bm;
  }

  while (true) {
    cli ();
    if (touchWake || !(PORTB.IN & PIN2_bm)) {
      sei ();
      break;
    }
    if (PIT_Tick) {
      PIT_Tick = false;
      sei ();
      if (checkPomodoroElapsed ()) {
        break;
      }
      continue;
    }
    sei ();
    sleep_cpu ();
  }
  RTC.PITINTCTRL = 0;
  clear_interrupt ();
  disableTouchInterrupt ();
  attiny_restoreAfterSleep ();
}

void initLume() {
  for (uint8_t i = 0; i < 10; i++) {
    displayNumber (i * 1111);
    for (uint8_t j = 0; j < 60; j++) {
      updateDisplay();
    }
  }
  if (!aw_begin()) {
    displayNumber (404);
    for (uint8_t j = 0; j < 2000; j++) {
      updateDisplay();
      //Serial.println (".");
      delay (1);
    }
  }

}

bool checkPomodoroElapsed () {
  RTCTime now;
  rx8111_getTime (now);
  uint32_t now_insec = now.second + now.minute * 60 + now.hour * 3600UL;
  uint32_t elapsed_insec = (now_insec + 86400UL - PomStart_insec) % 86400UL;
  bool pomodoroElapsed = PomTimer_insec <= elapsed_insec;
  if (pomodoroElapsed) pomodoroSessionElapsed = true;
  return pomodoroElapsed;
}

float readVoltage (uint8_t iterations) {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < iterations; i++) {
    sum += analogRead (BAT_SENSE);
    delay (2);
  }
  return (sum / iterations) * 5.02f / 1023.0f;

}

bool holdDisplay (uint32_t duration, bool checkEnable) {
  uint32_t previousTime = millis ();
  aw_update_DIFF();
  while ((millis() - previousTime) <= duration)  {
    updateDisplay ();
    if (checkEnable && checkCurrentEvent ()) return false;
  }
  return true;
}

uint16_t convert_sectodisplay (uint32_t t_insec) {
  return (t_insec / 60) * 100 + t_insec % 60;
}

void blinkDisplay() {
  for (uint8_t i = 0; i < 30; i++) {
    displayNumber (0000);
    displayDots (1, 1);
    if (!holdDisplay (750, 1)) return;
    aw_update_DIFF();
    clearDisplay ();
    displayDots (0, 0);
    if (!holdDisplay (250, 1)) return;
  }
}

bool checkCurrentEvent () {
  aw_update_DIFF();
  if (((touchEvents >> 1) & 0b00000001) || ((touchEvents >> 2) & 0b00000001) || ((touchEvents >> 3) & 0b00000001) || ((touchEvents >> 6) & 0b00000001)) {
    return true;
  }
  return false;
}

void displayPomRemaining () {
  RTCTime now;
  rx8111_getTime (now);
  uint32_t now_insec = now.second + now.minute * 60 + now.hour * 3600UL;
  uint32_t elapsed_insec = (now_insec + 86400UL - PomStart_insec) % 86400UL;
  uint32_t PomDiff_insec = (PomTimer_insec <= elapsed_insec) ? 0 : PomTimer_insec - elapsed_insec; // remaining time

  displayNumber (convert_sectodisplay (PomDiff_insec));
}

void attiny_prepareSleep() {

  ADC0.CTRLA &= ~ADC_ENABLE_bm;
  
  PORTA.PIN2CTRL = PORT_ISC_INPUT_DISABLE_gc;
  PORTA.PIN4CTRL = PORT_ISC_INPUT_DISABLE_gc;
  PORTA.PIN5CTRL = PORT_ISC_INPUT_DISABLE_gc;
  PORTA.PIN6CTRL = PORT_ISC_INPUT_DISABLE_gc;
  PORTA.PIN7CTRL = PORT_ISC_INPUT_DISABLE_gc;
  PORTB.PIN4CTRL = PORT_ISC_INPUT_DISABLE_gc;
  PORTB.PIN5CTRL = PORT_ISC_INPUT_DISABLE_gc;
  
  pinMode (PIN_PC3, OUTPUT);
  pinMode (PIN_PC2, OUTPUT);
  pinMode (PIN_PC1, OUTPUT);
  pinMode (PIN_PC0, OUTPUT);
  pinMode (PIN_PA3, OUTPUT);
}

void attiny_restoreAfterSleep() {
  disableTouchInterrupt();
  aw_update_DIFF ();
  clear_interrupt();
  ADC0.CTRLA |= ADC_ENABLE_bm;
  aw_update_DIFF ();
  initDisplay();
  aw_update_DIFF ();
}
