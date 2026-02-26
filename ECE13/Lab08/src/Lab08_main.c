/** AUTHOR: Caleb Shin (casushin@ucsc.edu)
 * @file    Lab08_main_template.c
 *
 * @author Caleb Shin
 *
 * @date November 20
 */
// **** Include libraries here ****
// Standard libraries.
#include <stdio.h>

// Course library.
#include <Adc.h>
#include <BOARD.h>
#include <Buttons.h>
#include <Leds.h>
#include <Oled.h>
#include <Timers.h>
#include <Ascii.h>

// **** Set any macros or preprocessor directives here ****

// **** Set any local typedefs here ****
typedef enum
{
    SETUP,
    SELECTOR_CHANGE_PENDING,
    COOKING,
    RESET_PENDING
} OvenState;

typedef enum
{
    MODE_BAKE,
    MODE_TOAST,
    MODE_BROIL
} OvenMode;

typedef enum
{
    TEMP,
    TIME
} InputSelection;

typedef struct
{
    OvenState state;
    int temperature;         // temp in deg F
    int cookStartTime;       // cook start time (in seconds)
    int cookTime;            // remaining cook time (cookStartTime - elapsed cook time), calculated in seconds
    OvenMode mode;           // cooking mode as defined in above enum
    int buttonPressLength;   // button press length
    int powerButtonPress;    //"power button" for cook button press length
    InputSelection inputSel; // ADC selection as defined in above enum
    // add more members to this struct
} OvenData;

// **** Declare any datatypes here ****
struct AdcResult
{
    uint8_t event;
    uint16_t value;
};
// **** Define any module-level, global, or external variables here ****
static volatile OvenData oven;
static volatile ButtonEventFlags buttonEvents;
static volatile struct AdcResult adcResult;
static volatile uint16_t TIMER_TICK = FALSE;
static volatile uint16_t freerunner = 0;
static uint16_t ADCLastValue = 0;
static int tickCounter = 0;
#define ADC_DIFF_THRESHOLD 30
#define BROIL_TEMP 500
#define BAKE_DEFAULT_TEMP 350
#define DEFAULT_COOK_TIME 1
#define LONG_THRESHOLD 5

// **** Put any helper functions here ****

/* This function will update your OLED to reflect the state. */
void updateOvenOLED(void)
{
    OLED_On();
    OLED_Clear(OLED_COLOR_BLACK);
    char OLEDstr[256] = "";
    char ToasterTop[8] = "";
    char ToasterTopOff[8] = "";
    char ToasterBot[8] = "";
    char ToasterBotOff[8] = "";
    sprintf(ToasterTop, "|%s%s%s%s%s|", OVEN_TOP_ON, OVEN_TOP_ON, OVEN_TOP_ON, OVEN_TOP_ON, OVEN_TOP_ON); // the toaster in the video is five char wide so i will use five char width
    sprintf(ToasterTopOff, "|%s%s%s%s%s|", OVEN_TOP_OFF, OVEN_TOP_OFF, OVEN_TOP_OFF, OVEN_TOP_OFF, OVEN_TOP_OFF);
    sprintf(ToasterBot, "|%s%s%s%s%s|", OVEN_BOTTOM_ON, OVEN_BOTTOM_ON, OVEN_BOTTOM_ON, OVEN_BOTTOM_ON, OVEN_BOTTOM_ON);
    sprintf(ToasterBotOff, "|%s%s%s%s%s|", OVEN_BOTTOM_OFF, OVEN_BOTTOM_OFF, OVEN_BOTTOM_OFF, OVEN_BOTTOM_OFF, OVEN_BOTTOM_OFF);
    if (oven.state == SETUP || oven.state == COOKING || oven.state == SELECTOR_CHANGE_PENDING || oven.state == RESET_PENDING) // if state is defined
    {
        if (oven.mode == MODE_BAKE) // if we are in BAKE mode,
        {
            if (oven.state != COOKING && oven.state != RESET_PENDING) // we're in SETUP mode (or if selection may change)
            {
                if (oven.inputSel == TIME) // time change mode
                {
                    sprintf(OLEDstr, "%s Mode: Bake\n|     | >Time: %d:%02d\n|-----| Temp: %d%sF\n%s", ToasterTopOff, oven.cookStartTime / 60, oven.cookStartTime % 60, oven.temperature, DEGREE_SYMBOL, ToasterBotOff);
                    OLED_DrawString(OLEDstr);
                }
                if (oven.inputSel == TEMP) // temp change mode
                {
                    sprintf(OLEDstr, "%s Mode: Bake\n|     | Time: %d:%02d\n|-----| >Temp: %d%sF\n%s", ToasterTopOff, oven.cookStartTime / 60, oven.cookStartTime % 60, oven.temperature, DEGREE_SYMBOL, ToasterBotOff);
                    OLED_DrawString(OLEDstr);
                }
            }
            else
            { // if cooking?
                sprintf(OLEDstr, "%s Mode: Bake\n|     | Time: %d:%02d\n|-----| Temp: %d%sF\n%s", ToasterTop, oven.cookTime / 60, oven.cookTime % 60, oven.temperature, DEGREE_SYMBOL, ToasterBot);
                OLED_DrawString(OLEDstr);
            }
        }
        if (oven.mode == MODE_TOAST) // same logic follows
        {
            if (oven.state != COOKING && oven.state != RESET_PENDING)
            {
                sprintf(OLEDstr, "%s Mode: Toast\n|     | Time: %d:%02d\n|-----|\n%s", ToasterTopOff, oven.cookStartTime / 60, oven.cookStartTime % 60, ToasterBotOff);
                OLED_DrawString(OLEDstr);
            }
            else
            {
                sprintf(OLEDstr, "%s Mode: Toast\n|     | Time: %d:%02d\n|-----|\n%s", ToasterTopOff, oven.cookTime / 60, oven.cookTime % 60, ToasterBot);
                OLED_DrawString(OLEDstr);
            }
        }
        if (oven.mode == MODE_BROIL)
        {
            if (oven.state != COOKING && oven.state != RESET_PENDING)
            {
                sprintf(OLEDstr, "%s Mode: Broil\n|     | Time: %d:%02d\n|-----| Temp: %d%sF\n%s", ToasterTopOff, oven.cookStartTime / 60, oven.cookStartTime % 60, BROIL_TEMP, DEGREE_SYMBOL, ToasterBotOff);
                OLED_DrawString(OLEDstr);
            }
            else
            {
                sprintf(OLEDstr, "%s Mode: Broil\n|     | Time: %d:%02d\n|-----| Temp: %d%sF\n%s", ToasterTop, oven.cookTime / 60, oven.cookTime % 60, BROIL_TEMP, DEGREE_SYMBOL, ToasterBotOff);
                OLED_DrawString(OLEDstr);
            }
        }
        OLED_Update();
    }
}
/* This function will execute your state machine.
 * It should ONLY run if an event flag has been set.
 */
void runOvenSM(void)
{
    if (oven.state == COOKING && TIMER_TICK) // if we ARE cooking, and tick is true (htim2 has tripped)
    {
        TIMER_TICK = FALSE; // consume the tick
        tickCounter++;
        if (tickCounter >= 5) // make sure we're going every second, instead of 5 times each second (5Hz vs 1Hz)
        {
            tickCounter = 0;
            oven.cookTime--;                                        // decrement the cook time
            int elapsedTime = oven.cookStartTime - oven.cookTime;   // calculate the amount of time spent
            int eighthLength = oven.cookStartTime / 8;              // calculate how long "one eighth" of the total time is
            if (elapsedTime % eighthLength == 0 && elapsedTime > 0) // if we're not at zero time, and we've passed an eighth
            {
                int ledsOn = 8 - (elapsedTime / eighthLength); // calculate how many LEDs we need on
                if (ledsOn < 0)                                // just in case we're actually already stopped, do a quick case test
                {
                    ledsOn = 0;
                }
                uint8_t ledPattern = 0xFF >> (8 - ledsOn); // make a bitmasked pattern for LEDs
                LEDs_Set(ledPattern);                      // update LEDs
            }
            if (oven.cookTime <= 0) // if oven has no more time left
            {
                oven.state = SETUP; // finished
                LEDs_Set(0x00);     // turn off every LED
            }
            updateOvenOLED();
        }
    }
    uint8_t currentEvent = buttonEvents;
    if (currentEvent != BUTTON_EVENT_NONE) // if we have a button event,
    {
        if (currentEvent & BUTTON_EVENT_3UP && oven.state != COOKING) // if button 3 is actively being pressed,
        {
            oven.buttonPressLength = freerunner; // record the starting point of when it was pressed
            oven.state = SELECTOR_CHANGE_PENDING;
        }
        if (currentEvent & BUTTON_EVENT_3DOWN && oven.state != COOKING) // if button 3 is up,
        {
            int pressDuration = freerunner - oven.buttonPressLength;                      // find how long the press was by subtracting current freerunner increment by the last known press of button
            if (pressDuration >= LONG_THRESHOLD && oven.state == SELECTOR_CHANGE_PENDING) // if it's a long press (and we're not cooking or holding the button)
            {
                oven.state = SETUP;
                if (oven.mode == MODE_BAKE) // if mode is bake, change to broil.
                {
                    oven.mode = MODE_BROIL;
                    oven.temperature = BROIL_TEMP;
                    oven.cookStartTime = DEFAULT_COOK_TIME;
                }
                else if (oven.mode == MODE_BROIL) // if mode broil, change toast
                {
                    oven.mode = MODE_TOAST;
                    oven.cookStartTime = DEFAULT_COOK_TIME;
                }
                else
                { // if mode toast, change bake
                    oven.mode = MODE_BAKE;
                    oven.cookStartTime = DEFAULT_COOK_TIME;
                    oven.temperature = BAKE_DEFAULT_TEMP;
                }
            }
            else if (pressDuration < LONG_THRESHOLD)
            { // if it's a short press
                oven.state = SETUP;
                if (oven.mode == MODE_BAKE && oven.state == SETUP) // if it's bake and we're still on setup
                {
                    if (oven.inputSel == TIME) // if input selection is time
                    {
                        oven.inputSel = TEMP; // change to temp
                    }
                    else
                    {
                        oven.inputSel = TIME; // else change to time
                    }
                }
            }
        }
        if (currentEvent & BUTTON_EVENT_4UP) // if we're experiencing a BTN4 press?
        {
            oven.powerButtonPress = freerunner; // do the same thing as with BTN3 to check for the interval
            oven.state = RESET_PENDING;
        }
        if (currentEvent & BUTTON_EVENT_4DOWN) // if BTN4 has been lifted
        {
            int powerPress = freerunner - oven.powerButtonPress;                          // same as above logic, however now for BTN4 (how long did we press it for?)
            if (powerPress < LONG_THRESHOLD && oven.state == RESET_PENDING && TIMER_TICK) // if we make a short press
            {
                oven.state = COOKING;               // we are cooking
                oven.cookTime = oven.cookStartTime; // set cookTime equal to the time we set
                LEDs_Set(0xFF);                     // turn every single LED on
            }
            else if (powerPress >= LONG_THRESHOLD && oven.state == RESET_PENDING && TIMER_TICK) // if we make a long press
            {
                oven.state = SETUP; // reset
                LEDs_Set(0x00);     // turn every single LED off just in case
            }
        }
        updateOvenOLED();
        buttonEvents &= ~currentEvent; // edge case statement to make sure we're not forgetting a re-write/accidentally re-writing buttonEvents
    }
    if (adcResult.event == TRUE) // if we sense ADC activity
    {
        uint8_t top8bits = (adcResult.value >> 4); // top 8 bits of ADC
        if (oven.state == SETUP)                   // if we're in setup mode,
        {
            if (oven.mode == MODE_BAKE)
            {
                if (oven.inputSel == TEMP) // if temp selection
                {
                    oven.temperature = (uint16_t)(top8bits + 300); // if in bake mode, able to adjust temp
                }
                else if (oven.inputSel == TIME) // if time selection
                {
                    oven.cookStartTime = (uint16_t)(top8bits + 1); // also able to adjust time.
                }
            }
            else if (oven.mode == MODE_BROIL) // broil should only be able to adjust time
            {
                oven.cookStartTime = (uint16_t)(top8bits + 1);
            }
            else if (oven.mode == MODE_TOAST) // toast should only be able to adjust temp
            {
                oven.cookStartTime = (uint16_t)(top8bits + 1);
            }
        }
        updateOvenOLED();
        adcResult.event = FALSE;
    }
}
int main()
{
    BOARD_Init();
    Buttons_Init();
    LEDs_Init();
    Timers_Init();
    ADC_Init(ADC_CONTINUOUS_INTERRUPT); // See the typedef of Adc_Modes_t in Adc.h for the ADC configuration options.
    Timers_Start(&htim2);
    Timers_Start(&htim3);
    HAL_ADC_Start_IT(&hadc1);
    OLED_Init();

    printf(
        "Welcome to Caleb's Lab08 (Toaster Oven)."
        "Compiled on %s %s.\n\r",
        __TIME__,
        __DATE__);

    // Initialize state machine (and anything else you need to init) here.
    oven.state = SETUP;    // init oven as Setup
    oven.mode = MODE_BAKE; // just make it bake mode as per default (woohoo)
    while (1)
    {
        runOvenSM();
    };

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
    if (htim == &htim2) // This will be triggered every TIM2_DEFAULT_FREQ_HZ
    {
        /***************************************************************************
         * Your code goes in between this comment and the following one with
         * asterisks.
         **************************************************************************/
        TIMER_TICK = TRUE; // every htim2, update tick
        freerunner++;      // increment the global free running counter

        /***************************************************************************
         * Your code goes in between this comment and the preceding one with
         * asterisks.
         **************************************************************************/
    }
    else if (htim == &htim3) // This will be triggered every TIM3_DEFAULT_FREQ_HZ
    {
        /***************************************************************************
         * Your code goes in between this comment and the following one with
         * asterisks.
         **************************************************************************/
        buttonEvents |= Buttons_CheckEvents();
        /***************************************************************************
         * Your code goes in between this comment and the preceding one with
         * asterisks.
         **************************************************************************/
    }
}

/**
 * This is the interrupt for the ADC1 peripheral. It will trigger whenever a new
 * ADC reading is available in the ADC when you are configured as
 * ADC_CONTINUOUS_INTERRUPT or ADC_SINGLE_SHOT_INTERRUPT.
 */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    if (hadc == &hadc1)
    {
        /***************************************************************************
         * Your code goes in between this comment and the following one with
         * asterisks.
         **************************************************************************/
        uint16_t adcRaw = HAL_ADC_GetValue(hadc);                                                         // grab current ADC value
        if ((adcRaw > ADCLastValue + ADC_DIFF_THRESHOLD) || (adcRaw < ADCLastValue - ADC_DIFF_THRESHOLD)) // compare to see if the recent value grab is too chaotic
        {
            ADCLastValue = adcRaw;    // if it's not, update the previous value with new current value
            adcResult.value = adcRaw; // update the struct as well
            adcResult.event = TRUE;   // trip flag and make event true
        }
        /***************************************************************************
         * Your code goes in between this comment and the preceding one with
         * asterisks.
         **************************************************************************/
    }
}
