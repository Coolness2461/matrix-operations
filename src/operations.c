#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "utility.h"
#include "operations.h"


double** allocateMatrix(int rows, int cols) {

    double **matrix = malloc(rows * sizeof(*matrix));

    if (matrix == NULL) {
        printf("Error: memory allocation failed");
        return NULL;
    }

    for (int i=0; i<rows; i++) {
        matrix[i] = malloc(cols * sizeof(double));

        if (matrix[i] == NULL) {
            for (int j=0; j<i; j++) {
                free(matrix[j]);
            }
            free(matrix);
            printf("Error: memory allocation failed");
            exit(1);
        }
    }
    
    
    return matrix; 
}

void freeMatrix(double **matrix, int rows) {
    for (int i=0; i<rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
    return;
}


double** addMatrices(double **A, double **B, int nA, int mA, int nB, int mB) {
    if (nA != nB || mA != mB) {
        printf("Error: Matrix addition requires same dimensions.\n");
        return NULL;
    }

    double **C = allocateMatrix(nA, mA);
    if (C == NULL) {
        printf("Error: Memory allocation for C failed\n");
        return NULL;
    }

    for (int i = 0; i < nA; i++)
        for (int j = 0; j < mA; j++)
            C[i][j] = A[i][j] + B[i][j];      

    return C;
}

double** subtractMatrices(double **A, double **B, int nA, int mA, int nB, int mB) {
    
    if (nA != nB || mA != mB) {
        printf("Error: Matrix subtraction requires same dimensions.\n");
        return NULL;
    }

    double **C = allocateMatrix(nA, mA);
    if (C == NULL) {
        printf("Error: Memory allocation for C failed\n");
        return NULL;
    }

    for (int i = 0; i < nA; i++)
        for (int j = 0; j < mA; j++)
            C[i][j] = A[i][j] - B[i][j];     

    return C;

}

double** multiplicationMatrices(double **A, double **B, int nA, int mA, int nB, int mB) {
    if (mA != nB) {
        printf("Error: Matrix multiplication requires col A = row B\n");
        return NULL;
    }

    double** C = allocateMatrix(nA, mB);
    if (C == NULL) {
        printf("Error: Memory allocation for C failed\n");
        return NULL;
    }

    for (int i=0; i<nA; i++) {
        for (int j=0; j<mB; j++) {
            C[i][j] = 0;
            for (int k=0; k<mA; k++) {
                C[i][j] += (A[i][k] * B[k][j]); 
            }
        }
    }

    return C;
}

double** transposeMatrices(double **A, int nA, int mA) {

    double** C = allocateMatrix(mA, nA);
    if (C == NULL) {
        printf("Error: Memory allocation for C failed\n");
        return NULL;
    }

    for (int i=0; i<mA; i++) {
        for (int j=0; j<nA; j++) {
            C[i][j] = A[j][i];
        }
    }

    return C;
}

double** SolveAxB(double **A, double **B, int nA, int mA, int nB, int mB) {
    if (mB != 1) {
        printf("Error: B is not an nx1 matrix\n");
        return NULL;
    } else if (nB != nA) {
        printf("Error: A and B do not have identical rows\n");
        return NULL;
    } else if (nA != mA) {
        printf("Error: A is not a square matrix\n");
        return NULL;
    }

    double** C = allocateMatrix(nA, mA);
    if (C == NULL) {
        printf("Error: Memory allocation for C failed\n");
        return NULL;
    }
    for (int i=0; i<nA; i++) {
        for (int j=0; j<mA; j++) {
            C[i][j] = A[i][j];
        }
    }
    double **D = allocateMatrix(nB,mB);
    if (D == NULL) {
        printf("Error: Memory allocation for D failed\n");
        freeMatrix(C, nA);
        return NULL;
    }
    for (int i=0; i<nB; i++) {
        D[i][0] = B[i][0];
    }

    //Row Reduced
    for (int k=0; k<nA-1; k++) {
        if (fabs(C[k][k]) < 1e-10) {
            int swap = -1;

            for (int l=k+1; l<nA; l++) {
                if (fabs(C[l][k]) >= 1e-10) {
                    swap = l;
                    break;
                }
            }
            if (swap == -1) {
                printf("Error: Matrix A is singular and cannot be solved\n");
                freeMatrix(C, nA);
                freeMatrix(D, nB);
                return NULL;
            }
                for (int j=0; j<mA; j++) {
                    double temp = C[k][j];
                    C[k][j] = C[swap][j];
                    C[swap][j] = temp;
                }
                    double temp = D[k][0];
                    D[k][0] = D[swap][0];
                    D[swap][0] = temp;
        }
    for (int i=k+1; i<nA; i++) {
            double mult = C[i][k]/C[k][k];
            for (int j=0; j<mA; j++) {
                C[i][j] -= C[k][j] * mult;
        }
                D[i][0] -= D[k][0] * mult;
    }
}
    if (C[nA-1][nA-1] == 0) {
        printf("Error: Matrix A is singular and cannot be solved.\n");
        freeMatrix(C, nA);
        freeMatrix(D, nB);
        return NULL;
}

    //Eshilon Form
    for (int k=nA-1; k>0; k--) {
        for (int i=k-1; i>=0; i--) {
            double mult = C[i][k]/C[k][k];
            for (int j=0; j<mA; j++) {
                C[i][j] -= C[k][j] * mult;
        }
                D[i][0] -= D[k][0] * mult;
    }
}

    //RREF
    for (int i=0; i<nA; i++) {
        double pivot = C[i][i];

        for (int j=0; j<mA; j++) {
            C[i][j] /= pivot;
        }
        D[i][0] /= pivot;
    }

    freeMatrix(C,nA);

    return D;
}