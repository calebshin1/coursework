/**
 * @file    bounce_timers_template.c
 *
 * @author
 *
 * @date
 */

// **** Include libraries here ****
// Standard libraries.
#include <stdio.h>

// Course libraries.
#include <BOARD.h>
#include <Buttons.h>
#include <Timers.h>
#include <Leds.h>

// User libraries

// **** Set macros and preprocessor directives ****

// **** Declare any datatypes here ****
struct Timer
{
  uint8_t event;
  int16_t timeRemaining;
};

// **** Define global, module-level, or external variables here ****
#define TimerA_period 2
#define TimerB_period 3
#define TimerC_period 5
#define TimerA_ticks (TimerA_period * TIM4_DEFAULT_FREQ_HZ)
#define TimerB_ticks (TimerB_period * TIM4_DEFAULT_FREQ_HZ)
#define TimerC_ticks (TimerC_period * TIM4_DEFAULT_FREQ_HZ)
static volatile struct Timer TimerA = {.event = FALSE, .timeRemaining = 0},
                             TimerB = {.event = FALSE, .timeRemaining = 0},
                             TimerC = {.event = FALSE, .timeRemaining = 0}; // Set the initial event and timeRemaining for each timer here.

// **** Declare function prototypes ****

int main(void)
{
  BOARD_Init();
  Timers_Init();
  LEDs_Init();
  Timers_Start(&htim4);
  /***************************************************************************
   * Your code goes in between this comment and the following one with
   * asterisks.
   **************************************************************************/
  printf(
      "Welcome to Caleb's Lab07, Part 1 (bouce_timers)."
      "Compiled on %s %s.\n\r",
      __TIME__,
      __DATE__);
  while (1)
  { /*
     uint8_t state = LEDs_Get();  // check the status of all LEDs
     LEDs_Set(state | (1 << 0));  // turn on LED by updating the bit for LED 1 to be 1/on
     printf("LED 0");               // wait 50 ms
     LEDs_Set(state & ~(1 << 0));
     LEDs_Set(state | (1 << 1));  // turn on LED by updating the bit for LED 1 to be 1/on
     printf("LED 1");             // wait 50 ms
     LEDs_Set(state & ~(1 << 1));

     LEDs_Set(state | (1 << 2));  // turn on LED by updating the bit for LED 1 to be 1/on
     printf("LED 2");              // wait 50 ms
     LEDs_Set(state & ~(1 << 2));

     LEDs_Set(state | (1 << 3));  // turn on LED by updating the bit for LED 1 to be 1/on
     printf("LED 3");        // wait 50 ms
     LEDs_Set(state & ~(1 << 3));

     LEDs_Set(state | (1 << 4));  // turn on LED by updating the bit for LED 1 to be 1/on
     printf("LED 4");            // wait 50 ms
     LEDs_Set(state & ~(1 << 4));

     LEDs_Set(state | (1 << 5));  // turn on LED by updating the bit for LED 1 to be 1/on
     printf("LED 5");            // wait 50 ms
     LEDs_Set(state & ~(1 << 5));

     LEDs_Set(state | (1 << 6));  // turn on LED by updating the bit for LED 1 to be 1/on
     printf("LED 6");            // wait 50 ms
     LEDs_Set(state & ~(1 << 6));

     LEDs_Set(state | (1 << 7));  // turn on LED by updating the bit for LED 1 to be 1/on
     printf("LED 7");           // wait 50 ms
     LEDs_Set(state & ~(1 << 7));*/

    if (TimerA.event) // if we've tripped timerA,
    {
      printf("Timer A\n");         // let reader know timer A has tripped
      TimerA.event = FALSE;        // reset timer A. the same logic follows for the rest of the timers
      uint8_t state = LEDs_Get();  // check the status of all LEDs
      LEDs_Set(state | (1 << 4));  // turn on LED by updating the bit for LED 1 to be 1/on
      HAL_Delay(50);               // wait 50 ms
      LEDs_Set(state & ~(1 << 4)); // turn off LED by clearing the bit for LED 1 to be 0/off without affecting other bits (some Stack Overflow shenanigans in here)
    }
    if (TimerB.event)
    {
      printf("Timer B\n");
      TimerB.event = FALSE;
      uint8_t state = LEDs_Get();  // check the status of all LEDs
      LEDs_Set(state | (1 << 5));  // turn on LED by updating the bit for LED 2 to be 1/on
      HAL_Delay(50);               // wait 50 ms
      LEDs_Set(state & ~(1 << 5)); // turn off LED by clearing the bit for LED 2 to be 0/off without affecting other bits (some Stack Overflow shenanigans in here)
    }
    if (TimerC.event)
    {
      printf("Timer C\n");
      TimerC.event = FALSE;
      uint8_t state = LEDs_Get();  // check the status of all LEDs
      LEDs_Set(state | (1 << 6));  // turn on LED by updating the bit for LED 3 to be 1/on
      HAL_Delay(50);               // wait 50 ms
      LEDs_Set(state & ~(1 << 6)); // turn off LED by clearing the bit for LED 3 to be 0/off without affecting other bits (some Stack Overflow shenanigans in here)
    }
  }

  /***************************************************************************
   * Your code goes in between this comment and the preceding one with
   * asterisks.
   **************************************************************************/
  BOARD_End();
  while (1)
    ;
}

/**
 * This is the interrupt for the TIM peripheral. It will trigger whenever a timer
 * ticks over from its period to 0.
 *
 * It should not be called, and should communicate with main code only by using
 * module-level variables.
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim == &htim4) // This will be triggered every TIM4_DEFAULT_FREQ_HZ
  {
    /***************************************************************************
     * Your code goes in between this comment and the following one with
     * asterisks.
     **************************************************************************/
    if (--TimerA.timeRemaining == 0) // if timerA's time remaining minus one is equal to zero,
    {
      TimerA.event = TRUE;                 // we've iterated through all the ticks, so the timer should be tripping
      TimerA.timeRemaining = TimerA_ticks; // reset the tick counter. and again, the same logic follows for the rest of the timers
    }
    if (--TimerB.timeRemaining == 0)
    {
      TimerB.event = TRUE;
      TimerB.timeRemaining = TimerB_ticks;
    }
    if (--TimerC.timeRemaining == 0)
    {
      TimerC.event = TRUE;
      TimerC.timeRemaining = TimerC_ticks;
    }
    /***************************************************************************
     * Your code goes in between this comment and the preceding one with
     * asterisks.
     **************************************************************************/
  }
}
