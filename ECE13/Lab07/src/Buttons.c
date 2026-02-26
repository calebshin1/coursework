/**
 * @file  Buttons.h
 *
 * This library provides an interface to the 4 pushbuttons on the UCSC Nucleo IO
 * shield for the Nucleo development kit.
 *
 * This library relies on continuously polling the pins connected to the
 * pushbuttons. It then provides an event-based interface for use. The
 * resultant output are either UpEvents or DownEvents corresponding to
 * whether the button has been pushed-down or released.
 *
 * Be aware that the ButtonsInit() function exists for configuring the
 * appropriate pins on the STM32 processor and must be done before
 * ButtonsCheckEvents() will work.
 *
 * @date  11 Nov 2024
 */
#include <stdint.h>

// We rely on this file to define various macros for working with the hardware
// buttons.
#include "BOARD.h"
#include "Buttons.h"

/**
 * This function initializes the proper pins such that the buttons 1-4 may be
 * used.
 */
void Buttons_Init(void)
{
    __HAL_RCC_GPIOC_CLK_ENABLE(); // enabling the clocks on the GPIO ports we are using (as per lab manual)
    __HAL_RCC_GPIOD_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0}; // initialize GPIO pins for GPIOC buttons (PC4, PC5, PC12) (as per lab manual)
    GPIO_InitStruct.Pin = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_12;

    GPIO_InitStruct.Mode = GPIO_MODE_INPUT; // set the init struct to input mode (as per the lab manual)
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct); // write to the registers controlling the ports

    GPIO_InitStruct.Pin = GPIO_PIN_2;       // target and configure PD2
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct); // write to the registers controlling the port
}

/** Buttons_End()
 */
uint8_t Buttons_End(void)
{
    return 0;
}

/**
 * ButtonsCheckEvents function checks the current button states and returns
 * any events that have occured since its last call.  This function should be
 * called repeatedly in a Timer ISR, though it can be called in main() during
 * testing.
 *
 * In normal use, this function should only be used after ButtonsInit().
 *
 * This function should assume that the buttons start in an off state with value
 * 0. Therefore if no buttons are pressed when ButtonsCheckEvents() is first
 * called, BUTTONS_EVENT_NONE should be returned.
 *
 * @return  Each bit of the return value corresponds to one ButtonEvent flag,
 *          as described in Buttons.h.  If no events are detected,
 *          BUTTONS_EVENT_NONE is returned.
 *
 * Note that more than one event can occur simultaneously, though this
 * situation is rare. To handle this, the output should be a bitwise OR of
 * all applicable event flags.  For example, if button 1 was released at the
 * same time that button 2 was pressed, this function should return
 * (BUTTON_EVENT_1UP | BUTTON_EVENT_2DOWN).
 */
uint8_t Buttons_CheckEvents(void)
{
    static uint8_t lastRawState = 0; // making static values to track states and also the debounce counter, as Buttons_CE needs to know old values from old calls of itself
    static uint8_t stableState = 0;
    static uint8_t debounceCounter[4] = {0, 0, 0, 0};
    const uint8_t BUTTON_DOWN_EVENTS[4] = {BUTTON_EVENT_1DOWN, BUTTON_EVENT_2DOWN, BUTTON_EVENT_3DOWN, BUTTON_EVENT_4DOWN}; // not really sure how to create "events" in an elegant way so im going to use these arrays in the loop
    const uint8_t BUTTON_UP_EVENTS[4] = {BUTTON_EVENT_1UP, BUTTON_EVENT_2UP, BUTTON_EVENT_3UP, BUTTON_EVENT_4UP};

    uint8_t events = BUTTON_EVENT_NONE; // initialize events (what i will return); if nothing happens, it'll return EVENT_NONE
    uint8_t rawState = BUTTON_STATES(); // my call for BUTTON_STATES()!!!! no more than this.

    for (int i = 0; i < 4; i++) // iterate to check for each of the buttons.
    {
        uint8_t bitmask = (1 << i);                  // bitmasking to isolate the bit of interest (current iteration)
        _Bool rawPress = rawState & bitmask;         // are we currently pressing this button?
        _Bool lastRawPress = lastRawState & bitmask; // did we press the button recently (checking for debounce)?
        _Bool stable = stableState & bitmask;        // is the button of interest considered pressed after debouncing?
        // IF rawPress has changed, reset the debounce counter (back to BUTTONS_DEBOUNCE_PERIOD)
        if (rawPress != lastRawPress)
        {
            debounceCounter[i] = BUTTONS_DEBOUNCE_PERIOD;
        }
        // IF we haven't gone all the way through the debounce counter,
        else if (debounceCounter[i] > 0)
        {
            // start by stepping down the debounce counter (delaying)
            debounceCounter[i]--;
        }
        // if the debounce counter hits zero (we're done waiting, we have debounced)
        if (debounceCounter[i] == 0)
        {
            if (rawPress != stable) // if it is considered pressed (THERE IS A CHANGE AFTER THE DEBOUNCE), change stable to this new stableState (should use bitmask to update this)
            {
                if (rawPress)
                {
                    stableState |= bitmask; // button is pressed
                }
                else
                {
                    stableState &= ~bitmask; // button is released
                }

                if (rawPress)
                {
                    events |= BUTTON_DOWN_EVENTS[i]; // bitwise OR the current button's down event into the events 8bit (we are experiencing a press)
                }
                else
                {
                    events |= BUTTON_UP_EVENTS[i]; // bitwise OR the current button's up event into the events 8bit (we are NOT experiencing a press)
                }
            }
        }
    }
    // the if branch and for loop have finished!
    // update oldState to be the currentRawState (to use it as reference in a later call)
    lastRawState = rawState;
    return events;
}
