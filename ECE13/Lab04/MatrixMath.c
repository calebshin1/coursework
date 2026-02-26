/** Caleb Shin (casushin@ucsc.edu)
 * @file    MatrixMath.c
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
#include <math.h>

// User libraries:
#include "MatrixMath.h"
void MatrixPrint(float mat[DIM][DIM])
{
    printf("[%f, %f, %f]", mat[0][0], mat[0][1], mat[0][2]);
    printf("\n[%f, %f, %f]", mat[1][0], mat[1][1], mat[1][2]);   // I know this layout doesn't match the lab manual.. but it's easier on my eyes.
    printf("\n[%f, %f, %f]\n", mat[2][0], mat[2][1], mat[2][2]); // hard-coding this one as it makes more sense to do this rather than creating a bunch of variables to use in printf
}
int MatrixEquals(float mat1[DIM][DIM], float mat2[DIM][DIM])
{
    for (int i = 0; i < DIM; i++)
    {
        for (int a = 0; a < DIM; a++) // loop for moving about the matrix left to right, top to bottom
        {
            if (!((fabsf(mat1[i][a] - mat2[i][a])) <= (float)FP_DELTA))
            { // if the difference between two values in two matrices exceeds (and is not equal to) FP_Delta, we have a problem
                // printf("%f is the difference.. exceeds 0.0001, too great\n", fabs(mat1[i][a] - mat2[i][a]));
                // printf("%f, %f are not equal\n", mat1[i][a], mat2[i][a]);

                // ABOVE: checking for why exactly the equality statement will fail (succeed). I think I was having some FP math errors, because 0.000100 would be greater than 0.0001
                // I am going to leave that FP error as an edge case for now. Perhaps I'll come back to it later?
                return ERROR;
                break;
            }
        }
    }
    return SUCCESS;
}

void MatrixAdd(float mat1[DIM][DIM], float mat2[DIM][DIM], float result[DIM][DIM])
{
    for (int i = 0; i < DIM; i++)
    {
        for (int a = 0; a < DIM; a++)
        {
            result[i][a] = mat1[i][a] + mat2[i][a]; // add two values in the same "spot" of the matrix together.
        }
    }
}
void MatrixMultiply(float mat1[DIM][DIM], float mat2[DIM][DIM], float result[DIM][DIM])
{
    for (int r = 0; r < DIM; r++)
    {
        for (int c = 0; c < DIM; c++)
        {
            result[r][c] = 0.0;                    // just ensuring that result[][] has nothing in it before incrementing, this was causing some problems for me earlier
            for (int step = 0; step < DIM; step++) // aside from rows and columns, how many "steps" are needed to be taken at the other matrix
            {
                result[r][c] += (mat1[r][step]) * (mat2[step][c]); // adding the product of the two numbers to result.
            }
        }
    }
}
void MatrixScalarAdd(float x, float mat[DIM][DIM], float result[DIM][DIM])
{
    for (int i = 0; i < DIM; i++)
    {
        for (int a = 0; a < DIM; a++)
        {
            result[i][a] = mat[i][a] + x; // adding scalar to the individual value
        }
    }
}
void MatrixScalarMultiply(float x, float mat[DIM][DIM], float result[DIM][DIM])
{
    for (int i = 0; i < DIM; i++)
    {
        for (int a = 0; a < DIM; a++)
        {
            result[i][a] = (mat[i][a]) * x; // multiplying scalar to the individual value
        }
    }
}
float MatrixTrace(float mat[3][3])
{
    float diagonalSum = 0.0;
    for (int i = 0; i < DIM; i++)
    {
        diagonalSum += mat[i][i]; // The diagonals are only at 0,0; 1,1; 2,2. So I am using this simple one-liner and adding to a value for returning
    }
    return diagonalSum;
}
void MatrixTranspose(float mat[3][3], float result[3][3])
{
    for (int i = 0; i < DIM; i++)
    {
        for (int a = 0; a < DIM; a++)
        {
            result[i][a] = mat[a][i];
        }
    }
}
void MatrixSubmatrix(int i, int j, float mat[3][3], float submatrix[2][2])
{
    int subRow = 0; // the "row" within the 2x2 matrix, incremented separately from row because otherwise we'd be trying to add a value into a space that may not exist in the 2x2 matrix
    for (int row = 0; row < DIM; row++)
    {
        if (row == i) // if we're on the row we want to remove, skip this iteration
        {
            continue;
        }
        int subCol = 0; // the "col" within the 2x2 matrix, incremented separately from col because we might try adding into nowhere. Moved here because if col is at the beginning like subrow, it becomes 3 and 4, which is not in the submatrix
        for (int col = 0; col < DIM; col++)
        {
            if (col == j) // if we're on the column we want to remove, skip this iteration
            {
                continue;
            }
            submatrix[subRow][subCol++] = mat[row][col]; // we now add the value of wherever we are in mat[][] into a specific spot in result[][]. the iteration operator moved into submatrix, because otherwise we'd never put the last value of Col into submatrix.
        }
        subRow++; // next row in the submatrix..
    }
}
float SquareMatrixDeterminant(float mat[2][2])
{
    float det2x2 = 0.0;
    float a = mat[0][0];
    float b = mat[0][1];
    float c = mat[1][0];
    float d = mat[1][1];
    det2x2 = (a * d) - (b * c); // hardcoding the helper function here, basic det(2x2) formula
    return det2x2;
}
float MatrixDeterminant(float mat[3][3])
{
    float determinant = 0.0;
    float submatrix[2][2] = {{}, {}};
    int sign = -1;
    for (int i = 0; i < 1; i++)
    {
        for (int a = 0; a < DIM; a++)
        {
            MatrixSubmatrix(i, a, mat, submatrix);                                              // first get the submatrix of the values around mat[i][a]
            determinant += (pow(sign, a)) * (mat[i][a]) * (SquareMatrixDeterminant(submatrix)); //(-1)^a for alternating cofactors, mat[i][a] to multiply by the submatrix, helper function SquareMatrixDeterminant used for submatrix det
        }
    }
    return determinant;
}
int MatrixInverse(float mat[3][3], float result[3][3])
{
    float det = MatrixDeterminant(mat); // important first step for error checking
    float cofactor[3][3] = {{}, {}, {}};
    float transposed[3][3] = {{}, {}, {}};
    float submatrix[2][2] = {{}, {}};
    int sign = -1;
    if (det == 0.0) // if your determinant is zero, immediately quit the function and return error
    {
        return ERROR;
    }
    for (int i = 0; i < DIM; i++)
    {
        for (int a = 0; a < DIM; a++)
        {
            MatrixSubmatrix(i, a, mat, submatrix);                                  // find the submatrices first
            cofactor[i][a] = (pow(sign, a)) * (SquareMatrixDeterminant(submatrix)); // similar math to MatrixDeterminant, except missing the multiplication of mat[i][a], as per the lab manual
        }
    }
    float scalefactor = 1 / det;                           // multiplying by 1/det is scaling the cofactor matrix, so use this!
    MatrixTranspose(cofactor, transposed);                 // transpose the cofactor matrix
    MatrixScalarMultiply(scalefactor, transposed, result); // finally, scale the transposed cofactor matrix.
    return SUCCESS;                                        // hooray!
}