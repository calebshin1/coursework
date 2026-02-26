/**
 * @file    part2.c
 *
 * Convert temperatures from Fahrenheit to Celsius and Kelvin.
 *
 * @author  Roronoa Zoro (rorozoro3ucsc.edu)
 *
 * @date    January 1, 1970
 */
// Standard libraries.
#include <stdio.h>
#include <stdlib.h>

// Course libraries.
#include <BOARD.h>

/**
 * There can be only one!
 */
int main(void)
{
    BOARD_Init();
    while (1)
    {
        /***********************************************************************
         * Your code goes in between this comment and the following one with   *
         * asterisks.                                                          *
         **********************************************************************/
        // Declare variables.
        float fahr, celsius;
        int lower, upper, step;
        // Initialize variables.
        lower = 0;
        upper = 300;
        step = 20;
        fahr = lower;
        // Print out FAHR TO CEL table.
        char face[] = "    F     C";
        printf("%s\r\n", face); //perhaps initializing the string as a char outside of the printf wastes memory? i am unsure, and i know that this is different than what is in the lab manual, but it's something i tried off of the below linked website for format specifiers
        while (fahr <= upper)
        {
            celsius = (5.0 / 9.0) * (fahr - 32.0);
            printf("%7.1f %04.0f\r\n", (double)fahr, (double)celsius);
            //modified the format specifiers for the print statement. The linked website in the doc was a little confusing, so i used https://www.geeksforgeeks.org/c/format-specifiers-in-c/
            fahr = fahr + step;
        }
        printf("\r\n");
        // Print out KELV TO FAHR table.
        float kelv = lower;
        printf("    K       F\r\n"); 
        while (kelv <= upper)
        {
            fahr = (9.0/5.0) * (kelv - 273.15) + 32; //using online formula for K->F
            printf("%07.3f %7.1f\r\n", (double)kelv, (double)fahr); //format specifiers updated to match lab instructions
            
            kelv = kelv + step;
        }
        printf("\r\n");
        /***********************************************************************
         * Your code goes in between this comment and the preceding one with   *
         * asterisks.                                                          *
         **********************************************************************/
        HAL_Delay(3333);
    }
    BOARD_End();
    // Returning from main() is bad form in embedded environments.
    // So we sit and spin.
    while (1)
        ;
}
