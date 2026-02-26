/** Caleb Shin (casushin@ucsc.edu)
 * @file    Calculator_template.c
 *
 * Lab Two, the Calculator lab. This code will take several user inputs and provide an output after completing a user-specified mathematical operation.
 *
 * @author Caleb Shin (casushin@ucsc.edu)
 *
 * @date 12 August 2025
 */
// Standard libraries.
#include <stdio.h>
#include <math.h>

// Course libraries.
// BOARD.h contains useful #defines, e.g. "SUCCESS".
#include "BOARD.h"

// **** Declare function prototypes here. ****
double Add(double operand1, double operand2);
double Multiply(double operand1, double operand2);
double AbsoluteValue(double operand);
double FahrenheitToCelsius(double operand);
double CelsiusToFahrenheit(double operand);
double Tangent(double operand);
// Add more prototypes below.
double Subtract(double operand1, double operand2);
double Divide(double operand1, double operand2);
double Average(double operand1, double operand2);
double Round(double operand1);

void CalculatorRun(void)
{
    printf(
        "\n\nWelcome to Caleb's calculator program! Compiled at %s %s\n",
        __DATE__,
        __TIME__);
    // Replace this while(1) with your main code loop.

    while (1)
    {
        char operator; // initializing the operand char just to have it on hand
        char operators[11][1] = {"*", "/", "+", "-", "m", "a", "c", "f", "t", "q", "r"};
        double operand1;
        char binaries[5][1] = {"*", "+", "-", "/", "m"};
        double result;
        int inResult;
        printf("\nEnter a mathematical operator to perform  (*,/,+,-,m,a,c,f,t,q,r):  "); // printf to let user know first steps
        scanf("%s", &operator);                                                           // actually getting operand
        int isit = 0;                                                                     // setting up some sort of boolean thing
        for (int i = 0; i < 11; i++)
        { // starting for loop to check for operand
            if (*operators[i] == operator)
            {
                isit = 1; // if operand is found in the array of usable operands, make isit true
                break;    // if isit is true, get outta here!
            }
        }
        if (operator == *"q")
        {
            return;
        }
        else if (isit)
        { // the "beginning" of the main code loop

            printf("Enter the first operand:  "); // ask 4 operand1
            scanf("%lf", &operand1);              // grab operand1
            int isBinary = 0;                     // setup binary/unary check
            for (int i = 0; i < 5; i++)
            {
                if (*binaries[i] == operator)
                {                 // if the operator is in the list of binary operators,
                    isBinary = 1; // set isBinary to true, and get out of the loop
                    break;
                }
            }
            if (isBinary)
            { // if the operator is binary, come here!
                // code space for all binary operators
                double operand2;
                printf("Enter the second operand:  "); // binary operators need two operands!
                scanf("%lf", &operand2);               // grab second operand

                if (operator == *"+")
                { // ADD FUNCTION
                    result = Add(operand1, operand2);
                }
                if (operator == *"-")
                {
                    result = Subtract(operand1, operand2);
                }
                if (operator == *"*")
                {
                    result = Multiply(operand1, operand2);
                }
                if (operator == *"/")
                { // DIVIDE FUNCTION
                    result = Divide(operand1, operand2);
                    if (result == HUGE_VAL)
                    {
                        printf("Error: Cannot divide by zero!");
                        continue;
                    }
                }
                if (operator == *"m")
                { // AVERAGE FUNCTION
                    result = Average(operand1, operand2);
                }

                printf("Result of %f %c %f: %f", operand1, operator, operand2, result); // print the calculator output
            }
            else
            { // if the operator is unary, come here!
                if (operator == *"a")
                {
                    result = AbsoluteValue(operand1);
                    printf("Result of |%f|: %f", operand1, result);
                }
                if (operator == *"c")
                {
                    result = FahrenheitToCelsius(operand1);
                    printf("%f degrees Fahrenheit is %f degrees Celsius.", operand1, result);
                }
                if (operator == *"f")
                {
                    result = CelsiusToFahrenheit(operand1);
                    printf("%f degrees Celsius is %f degrees Fahrenheit.", operand1, result);
                }
                if (operator == *"t")
                {
                    result = Tangent(operand1);
                    printf("Result of tan(%f): %f", operand1, result);
                }
                if (operator == *"r")
                {
                    inResult = Round(operand1);                            // round double operand1 to integer inResult via Round()
                    printf("Result of round(%f): %d", operand1, inResult); // print a DOUBLE operand1 and an INTEGER inResult
                }
            }
        }
        else
        { // if the input operand is not a valid operand, print error message
            printf("%c Is not a valid operator!", operator);
            operator = 0;
        }
    }
}

/*******************************************************************************
 * Define the Add function here.
 ******************************************************************************/
double Add(double operand1, double operand2)
{
    double a = operand1, b = operand2, sum = 0.0;
    sum = a + b;
    return sum; // return the sum
}

/*******************************************************************************
 * Define the Subtract function here.
 ******************************************************************************/
double Subtract(double operand1, double operand2)
{
    double a = operand1, b = operand2, diff = 0.0;
    diff = a - b;
    return diff; // return the difference
}

/*******************************************************************************
 * Define the Multiply function here.
 ******************************************************************************/
double Multiply(double operand1, double operand2)
{
    double a = operand1, b = operand2, product = 0.0;
    product = a * b;
    return product; // return product
}

/*******************************************************************************
 * Define the Divide function here.
 ******************************************************************************/
double Divide(double operand1, double operand2)
{
    double a = operand1, b = operand2, quotient = 0.0;

    if (b == 0.0)
    {                    // if the denominator is zero..
        return HUGE_VAL; // restart the loop
    }
    else
    { // if the denominator is NOT zero..
        quotient = a / b;
        return quotient; // return a double quotient// call Divide()
    }
}

/*******************************************************************************
 * Define the Absolute Value function here.
 ******************************************************************************/
double AbsoluteValue(double operand1)
{
    double a = operand1;
    if (a < 0.0)
    { // if given operand is negative, multiply by negative 1 and return positive (absolute) value.
        a *= -1;
        return a;
    }
    else
    {
        return a; // no need to multiply by negative if the input operand is not negative itself
    }
}

/*******************************************************************************
 * Define the Fahrenheit to Celsius function here.
 ******************************************************************************/
double FahrenheitToCelsius(double operand1)
{
    double fahr = operand1, celsius = 0.0;

    celsius = (5.0 / 9.0) * (fahr - 32.0); // some celsius to fahr math copied from lab1
    return celsius;
}

/*******************************************************************************
 * Define the Celsius to Fahrenheit function here.
 ******************************************************************************/
double CelsiusToFahrenheit(double operand1)
{
    double celsius = operand1, fahr = 0.0;

    fahr = (celsius * (9.0 / 5.0)) + 32.0; // fahr to celsius math
    return fahr;
}

/*******************************************************************************
 * Define the Average function here.
 ******************************************************************************/
double Average(double operand1, double operand2)
{
    double a = operand1, b = operand2, avg = 0.0;
    avg = (a + b) / 2; // only two possible operands, so just add and div by 2
    return avg;
}

/*******************************************************************************
 * Define the Tangent function that takes input in degrees.
 ******************************************************************************/
double Tangent(double operand)
{
    operand = operand * (M_PI / 180); // convert the input operand to an equivalent amt in "degrees" first
    double a = tan(operand);          // print out tan(deg)
    return a;
}

/*******************************************************************************
 * Define the Round function here.
 * In order to receive the extra credit your calculator MUST CORRECTLY utilize
 * this function.
 ******************************************************************************/
double Round(double operand)
{
    double a = operand;
    int b = 0;
    if (a > 0.0)
    {                       // given that the input operand is positive,
        b = (int)(a + 0.5); // add 0.5 to the double (nearest whole num) and type cast to int.
    }
    else if (a < 0.0)
    {                       // given that it is negative,
        b = (int)(a - 0.5); // subtract 0.5 from the double (nearest whole (negative) num) and type cast to int
    }
    return b;
}
