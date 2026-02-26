/**
 * @file    ButtonsTest_template.c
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

// User libraries

// **** Set macros and preprocessor directives ****

// **** Declare any datatypes here ****

// **** Define global, module-level, or external variables here ****
volatile uint8_t buttonEvents = BUTTON_EVENT_NONE; // volatile as per lab manual for bounce_buttons, but i figure the volatility of this 8bit data is also useful for Buttons.c
// **** Declare function prototypes ****

int main(void)
{
  BOARD_Init();
  Timers_Init();
  /***************************************************************************
   * Your code goes in between this comment and the following one with
   * asterisks.
   **************************************************************************/
  Buttons_Init();
  Timers_Start(&htim2);
  printf(
      "Welcome to Caleb's Lab07, Part 4 (ButtonsTest). Compiled on %s %s.\n",
      __TIME__,
      __DATE__);

  printf("Please press some buttons!\n");
  while (1)
  {
    if (buttonEvents != BUTTON_EVENT_NONE)
    {
      printf("Event: ");
      for (int i = 0; i < 4; i++)
      {
        uint8_t downMask = (1 << (i * 2 + 1)); // BUTTON_EVENT_nDOWN
        uint8_t upMask = (1 << (i * 2));       // BUTTON_EVENT_nUP

        if (buttonEvents & downMask)
        {
          printf(" (DOWN)");
        }
        else if (buttonEvents & upMask)
        {
          printf(" (UP)  ");
        }
        else
        {
          printf(" (--)  ");
        }
      }

      printf("\n");
      buttonEvents = BUTTON_EVENT_NONE;
    }
    else
    {
      // printf("Nothing is happening!\n");
    }
  }
  /***************************************************************************
   * Your code goes in between this comment and the preceding one with
   * asterisks.
   **************************************************************************/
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
  if (htim == &htim2) // This will be triggered every TIM2_DEFAULT_FREQ_HZ
  {
    /***************************************************************************
     * Your code goes in between this comment and the following one with
     * asterisks.
     **************************************************************************/
    buttonEvents = Buttons_CheckEvents();
    /***************************************************************************
     * Your code goes in between this comment and the preceding one with
     * asterisks.
     **************************************************************************/
  }
}
