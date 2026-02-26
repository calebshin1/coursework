/**
 * @file    bounce_buttons_template.c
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


// User libraries.

// **** Set macros and preprocessor directives ****

// **** Declare any datatypes here ****

// **** Define global, module-level, or external variables here ****
static volatile ButtonEventFlags buttonEvents; // Filled in by the Timer's ISR. May contain multiple ButtonEventFlags events.
// **** Declare function prototypes ****


int main(void)
{
    BOARD_Init();
    Timers_Init();
    Buttons_Init();
    LEDs_Init();
    /***************************************************************************
     * Your code goes in between this comment and the following one with
     * asterisks.
     **************************************************************************/
    printf(
        "Welcome to Caleb's Lab07, Part 5 (bounce_buttons)."
        "Compiled on %s %s.\n\r",
        __TIME__,
        __DATE__
    );
    Timers_Start(&htim3);
    while(1)
    {
      if (buttonEvents != BUTTON_EVENT_NONE) //if the HAL_TIM callback triggers a button event,
      {
        uint8_t switches = SWITCH_STATES();
        _Bool switch1Up = switches & 0x02; //0x02 being the bit for switch 1, and we're only interested in switch 1, so checking for that

          for (int i = 0; i < 4; i++) //for every button,
          { 
            uint8_t upMask   = (1 << (i * 2)); // BUTTON_EVENT_nUP
            uint8_t downMask = (1 << (i * 2 + 1)); // BUTTON_EVENT_nDOWN

            _Bool shouldToggle = (switch1Up && (buttonEvents & upMask)) || (!switch1Up && (buttonEvents & downMask)); 
            //if switch 1 is UP, only UP events will make Bool true. if switch 1 is DOWN, only DOWN events will make Bool true.

            if (shouldToggle) //if shouldToggle is true 
            {
              uint8_t state = LEDs_Get(); //check LED status
              if (i == 0) //for button 1,
              {
                LEDs_Set(state | (1 << 0 | 1 << 1)); //turn on LED 1&2
                HAL_Delay(50);
                LEDs_Set(state & ~(1 << 0 | 1 << 1)); //turn off LED 1&2
              }
              else if (i == 1) //the logic is the same as above for every following button and LED pair.
              {
                LEDs_Set(state | (1 << 2 | 1 << 3));
                HAL_Delay(50);
                LEDs_Set(state & ~(1 << 2 | 1 << 3));
              }
              else if (i == 2) 
              {
                LEDs_Set(state | (1 << 4 | 1 << 5));
                HAL_Delay(50);
                LEDs_Set(state & ~(1 << 4 | 1 << 5));
              }
              else if (i == 3) 
              {
                LEDs_Set(state | (1 << 6 | 1 << 7));
                HAL_Delay(50);
                LEDs_Set(state & ~(1 << 6 | 1 << 7));
              }
            }
          }
          buttonEvents = BUTTON_EVENT_NONE; //reset buttonEvent to nothing
        }
    }
    /***************************************************************************
     * Your code goes in between this comment and the preceding one with
     * asterisks.
     **************************************************************************/
    BOARD_End();
    while (1);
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
    buttonEvents = Buttons_CheckEvents();
    /***************************************************************************
     * Your code goes in between this comment and the preceding one with
     * asterisks.
     **************************************************************************/
  }
}
