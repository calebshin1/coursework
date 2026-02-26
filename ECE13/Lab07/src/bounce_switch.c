/**
 * @file    bounce_switch_template.c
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
static volatile struct Timer TimerA = {.event = FALSE, .timeRemaining = 0};
#define UP 1
#define DOWN 0
uint8_t direction = UP;
uint8_t currentLED = 0; // position of LED.
// int LEDpositions[8] = {0, 1, 2, 3, 8, 9, 10, 11};
//  **** Declare function prototypes ****

int main(void)
{
  BOARD_Init();
  Timers_Init();
  LEDs_Init();
  /***************************************************************************
   * Your code goes in between this comment and the following one with
   * asterisks.
   **************************************************************************/
  Timers_Start(&htim3);
  printf(
      "Welcome to Caleb's Lab07, Part 2 (bounce_switch)."
      "Compiled on %s %s.\n\r",
      __TIME__,
      __DATE__);
  while (1)
  {
    if (TimerA.event)
    {
      TimerA.event = FALSE;

      if (direction == UP) // if our direction is going up,
      {
        if (currentLED == 7) // and we're at the end of the LED array,
        {
          direction = DOWN; // bounce the motion back downwards
          currentLED--;     // decrement currentLED in order to have the next LED in the downwards direction get set.
        }
        else
        {               // and we're not at the end of the LED array,
          currentLED++; // keep incrementing through the LED array.
        }
      }
      else if (direction == DOWN) // if our direction is going down,
      {
        if (currentLED == 0) // and we're at the end of the LED array (other end)
        {
          direction = UP; // bounce the motion back upwards
          currentLED++;   // increment currentLED in order to have the next LED in the upwards direction get set.
        }
        else
        {               // and we're not at the end of the LED array,
          currentLED--; // continue decrementing through the LED array (in the downwards direction)
        }
      }
      LEDs_Set(0x00);            // clear every single LED. absence of LEDs_Get() because we're overwriting all LED values
      LEDs_Set(1 << currentLED); // turn on the current LED
    }
    /*if (TimerA.event)
    {
      TimerA.event = FALSE;
      LEDs_Set(0x00); //clear every single LED. absence of LEDs_Get() because we're overwriting all LED values
      int RealLEDposition = -4;
      if (direction == UP)
      {
        if (currentLED == 3)
        {
          direction = DOWN;
          currentLED--;
        }
        else{
          currentLED++;
        }
        if (currentLED > 0)
        {
          RealLEDposition = currentLED + 4;
        }
      }
      if (direction == DOWN)
      {
        if (currentLED == -4)
        {
          direction = UP;
          currentLED++;
        }
        else{
          currentLED--;
        }
        if (currentLED < 0)
        {
          RealLEDposition = (-1)*(currentLED - 4);
        }
      }
      LEDs_Set(1 << RealLEDposition); //turn on the current LED
    }*/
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
  if (htim == &htim3) // This will be triggered every TIM3_DEFAULT_FREQ_HZ
  {
/***************************************************************************
 * Your code goes in between this comment and the following one with
 * asterisks.
 **************************************************************************/
#define slow 100   // ms delay
#define regular 50 // ms delay
#define speed 10   // ms delay
#define SWITCHES_FULL_ON 0x03
#define SWITCHES_FULL_OFF 0x00
    uint8_t states = SWITCH_STATES(); // get switch states, put into state variable
    int pace = 0;                     // arbitrary placeholder "pace" value to lod into TimerA.timeRemaining when needed

    if (states == SWITCHES_FULL_OFF) // are all the switches off? 0x00 = 0 in binary, meaning lowest possible value from the switch states
    {
      pace = slow;              // all switches off: set to slowest speed
      printf("going slowly\n"); // debugging prntln
    }
    if (states == SWITCHES_FULL_ON) // are all the switches on? meaning greatest possible value from the switch states
    {
      pace = speed;
      printf("going fast\n");
    }
    if (states != SWITCHES_FULL_OFF && states != SWITCHES_FULL_ON) // are the switches somewhere in between?
    {
      pace = regular;
      printf("going at a regular pace\n");
    }
    if (TimerA.timeRemaining > 0)
    {
      TimerA.timeRemaining--;
    }
    if (TimerA.timeRemaining == 0)
    {
      TimerA.event = TRUE;
      TimerA.timeRemaining = pace;
    }
    /***************************************************************************
     * Your code goes in between this comment and the preceding one with
     * asterisks.
     **************************************************************************/
  }
}
