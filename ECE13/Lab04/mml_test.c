/** Caleb Shin (casushin@ucsc.edu)
 * @file    mml_test_template.c
 *
 * @author Caleb Shin casushin@ucsc.edu
 *
 * @date October 20th 2025
 */
// **** Include libraries here ****
// Standard libraries.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// User libraries:
#include "MatrixMath.h"
// #include "MatrixMath.c"

// Module-level variables:
float matrix_one[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}; // a basic matrix that I will be using often
float identity[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};   // the identity matrix, useful for MatrixMult()
float result[3][3] = {{}, {}, {}};                          // empty result matrix, needed for every void function
int equalstest = 0;                                         // hard coded "number of times we have passed the test for MatrixEqual()"
int addtest = 0;                                            // same as above. anything ending with -"test" is like above
int multtest = 0;
int add_Stest = 0;
int mult_Stest = 0;
int tracetest = 0;
int transposetest = 0;
int dettest = 0;
int inversetest = 0;
int passcounter = 0;      // hard coded "how many times we have passed the tests"
double passpercent = 0.0; // hard coded "what percent of tests have we passed"

int main()
{
    printf(
        "Beginning casushin's mml test harness, compiled on %s %s\n",
        __DATE__,
        __TIME__);
    // MATRIX PRINT DEMONSTRATION
    printf("Demonstrating MatrixPrint():\n");
    MatrixPrint(matrix_one);
    // MATRIX EQUALS TESTING
    float matEQ1[3][3] = {{1, 4, 5}, {9, 0, 2}, {3, 7, 8}}; // random matrix
    float matEQ2[3][3] = {{1, 4, 5}, {9, 0, 2}, {3, 7, 8}}; // an identical random matrix, useful for testing MatrixEquals()
    if (MatrixEquals(matEQ1, matEQ2) == SUCCESS)
    {                 // if EQ1&EQ2 are the same, success!
        equalstest++; // we have passed a test.
    }
    if (MatrixEquals(matEQ1, matrix_one) == ERROR)
    {                 // if EQ1&matrix_one are NOT the same, success!
        equalstest++; // we have passed a test.
    }
    // MATRIX ADD TESTING
    float matAdd[3][3] = {{2, 4, 6}, {8, 10, 12}, {14, 16, 18}}; // this is matrix_one added to itself, used for my first MatrixAdd() test
    MatrixAdd(matrix_one, matrix_one, result);
    if (MatrixEquals(result, matAdd) == SUCCESS) // if matrix_one added to itself is equal to matAdd, Success!
    {
        addtest++;
    }
    MatrixAdd(result, result, result);
    if (MatrixEquals(result, matrix_one) == ERROR) // if result, which is equal to matAdd at this point, added to itself DOESN'T equal matrix one?? success!!
    {
        addtest++;
    }
    // MATRIX MULTIPLY TESTING
    float matMultA[3][3] = {{28, 25, 33}, {67, 58, 78}, {106, 91, 123}}; // this is matrix_one times EQ1 IN THAT ORDER
    float matMultB[3][3] = {{52, 62, 72}, {23, 34, 45}, {87, 105, 123}}; // this is EQ1 times matrix+one IN THAT ORDER
    MatrixMultiply(matrix_one, identity, result);
    if (MatrixEquals(result, matrix_one) == SUCCESS) // if matrix_one times the identity matrix is equal to matrix_one, success
    {
        multtest++;
    }
    MatrixMultiply(matrix_one, matEQ1, result); // if matrix_one times EQ1 is equal to MultA (and NOT MultB), success
    if (MatrixEquals(result, matMultA) == SUCCESS)
    {
        multtest++;
    }
    MatrixMultiply(matEQ1, matrix_one, result); // vice versa of above
    if (MatrixEquals(result, matMultB) == SUCCESS)
    {
        multtest++;
    }
    // MATRIX S.ADD TESTING
    float scalar = 1.0;                                       // arbitrary scalar value
    float matAddA[3][3] = {{2, 1, 1}, {1, 2, 1}, {1, 1, 2}};  // this is the identity matrix with a scalar of 1 added to it
    float matAddB[3][3] = {{2, 3, 4}, {5, 6, 7}, {8, 9, 10}}; // this is matrix_one with a scalar of 1 added to it
    MatrixScalarAdd(scalar, identity, result);
    if (MatrixEquals(result, matAddA) == SUCCESS) // if the identity matrix plus a scalar of 1 is equal to matAddA, success
    {
        add_Stest++;
    }
    MatrixScalarAdd(scalar, matrix_one, result); // if matrix_one with a scalar of 1 added to it is equal to matAddB, success
    if (MatrixEquals(result, matAddB) == SUCCESS)
    {
        add_Stest++;
    }
    // MATRIX S.MULTIPLY TESTING
    float scalingFactor = 2.0;
    float scaledMatA[3][3] = {{2, 0, 0}, {0, 2, 0}, {0, 0, 2}};      // identity matrix scaled by a scalar = 2
    float scaledMatB[3][3] = {{2, 4, 6}, {8, 10, 12}, {14, 16, 18}}; // matrix_one scaled by a scalar = 2
    MatrixScalarMultiply(scalingFactor, identity, result);
    if (MatrixEquals(result, scaledMatA) == SUCCESS) // if the identity matrix scaled by 2 is equal to scaledMatA, success
    {
        mult_Stest++;
    }
    MatrixScalarMultiply(scalingFactor, matrix_one, result); // if matrix_one scaled by 2 is equal to scaledMatB, success
    if (MatrixEquals(result, scaledMatB) == SUCCESS)
    {
        mult_Stest++;
    }
    // MATRIX TRACE TESTING
    float Trace1 = 3.0; // just creating the known values for the traces of the identity matrix and matrix_one. 
    float Trace2 = 15.0;
    if (MatrixTrace(identity) == Trace1)
    {
        tracetest++;
    }
    if (MatrixTrace(matrix_one) == Trace2)
    {
        tracetest++;
    }
    // MATRIX TRANSPOSE TESTING
    float transposedA[3][3] = {{1, 4, 7}, {2, 5, 8}, {3, 6, 9}}; // hardcoded transpose of matrix_one
    float transposedB[3][3] = {{0, 0, 1}, {0, 1, 0}, {1, 0, 0}}; // an INCORRECTLY transposed identity matrix.
    MatrixTranspose(matrix_one, result);
    if (MatrixEquals(result, transposedA) == SUCCESS)
    {
        transposetest++;
    }
    MatrixTranspose(identity, result);
    if (MatrixEquals(result, transposedB) == ERROR)
    {
        transposetest++;
    }
    // MATRIX DETERMINANT TESTING
    if (MatrixDeterminant(matrix_one) == 0.0) // by an online calculator, det(matrix_one) is 0.
    {
        dettest++;
    }
    if (MatrixDeterminant(identity) == 1.0) // the det of any identity matrix is always 1
    {
        dettest++;
    }
    // MATRIX INVERSE TESTING
    float EQ1Inverse[3][3] = {{-0.378378, 0.081081, 0.216216}, {-1.783783, -0.189189, 1.162162}, {1.702702, 0.135135, -0.972972}}; // from an internet matrix inverse calculator
    MatrixInverse(matEQ1, result);
    if (MatrixEquals(result, EQ1Inverse) == SUCCESS) // THIS TEST WILL NOT PASS BECAUSE OF FLOATING POINT ERROR. PRINTING THE MatrixInverse() DISPLAYS THE CORRECT MATRIX
    {
        inversetest++;
    }
    if (MatrixInverse(matrix_one, result) == ERROR) // testing edge case to see if MatrixInverse() properly outputs an error when det(mat) = 0
    {
        inversetest++;
    }

    // some pass number algebra
    passcounter = equalstest + addtest + multtest + add_Stest + mult_Stest + tracetest + transposetest + dettest + inversetest; // adding each # of (hardcoded) passes into passcounter
    passpercent = ((double)passcounter / 19.0) * 100.0;                                                                         // calculating what the percentage of passes is
    // CLOSING PRINT STATEMENTS
    printf("PASSED (%d/2): MatrixEquals()\n", equalstest);
    printf("PASSED (%d/2): MatrixAdd()\n", addtest);
    printf("PASSED (%d/3): MatrixMultiply()\n", multtest);
    printf("PASSED (%d/2): MatrixScalarAdd()\n", add_Stest);
    printf("PASSED (%d/2): MatrixScalarMultiply()\n", mult_Stest);
    printf("PASSED (%d/2): MatrixTrace()\n", tracetest);
    printf("PASSED (%d/2): MatrixTranspose()\n", transposetest);
    printf("PASSED (%d/2): MatrixDeterminant()\n", dettest);
    printf("PASSED (%d/2): MatrixInverse()\n", inversetest);
    printf("%d out of 19 functions passed (%3.1f%%)", passcounter, passpercent);
}
