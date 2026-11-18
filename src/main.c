#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "operations.h"
#include "utility.h"

int main(int argc, char *argv[]) {
    srand(time(NULL));

    if (argc < 3) {
        printf("Error: No proper input given\n");
        return 1;
    }

    char op = argv[2][0];
    if (op != '+' && op != '-' && op != '*' && op != 'T' && op != 's') {
        printf("Error: Invalid Input\n");
        return 1;
    }

    if ((op == 'T' && argc != 5) || (op != 'T' && argc != 7)) {
        printf("Error: Invalid Input\n");
        return 1;
    }

    int print_flag = atoi(argv[1]);
    if (print_flag != 0 && print_flag != 1) {
        printf("Error: Invalid Input\n");
        return 1;
    }
    int nA = atoi(argv[3]);
    int mA = atoi(argv[4]);
    int nB;
    int mB;
    if (nA <= 0 || mA <= 0) {
        printf("Error: Invalid Input\n");
        return 1;
    }
    
    double **A = allocateMatrix(nA, mA);
    double **B;
    if (A == NULL) {
        printf("Error: Memory allocation for A failed\n");
        return 1;
    }

    fillRandom(A, nA, mA);
    if (print_flag == 1) {
        printMatrix(A, nA, mA);
    }

    if (op != 'T') {
        nB = atoi(argv[5]);
        mB = atoi(argv[6]);
        if (nB <= 0 || mB <= 0) {
        printf("Error: Invalid Input\n");
        freeMatrix(A, nA);
        return 1;
        }   

        B = allocateMatrix(nB, mB);
        if (B == NULL) {
            printf("Error: Memory allocation for B failed\n");
            freeMatrix(A, nA);
            return 1;
        }
        fillRandom(B, nB, mB);
        if (print_flag == 1) {
            printMatrix(B, nB, mB);
        }
    }

    
    double **result = NULL; 
    if (op == '+') {
        result = addMatrices(A, B, nA, mA, nB, mB);
        freeMatrix(A, nA);
        freeMatrix(B, nB);
    } else if (op == '-') {
        result = subtractMatrices(A, B, nA, mA, nB, mB);
        freeMatrix(A, nA);
        freeMatrix(B, nB);
    } else if (op == '*') {
        result = multiplicationMatrices(A, B, nA, mA, nB, mB);
        freeMatrix(A, nA);
        freeMatrix(B, nB);
    } else if (op == 'T') {
        result = transposeMatrices(A, nA, mA);
        freeMatrix(A, nA);
    } else if (op == 's') {
        result = SolveAxB(A, B, nA, mA, nB, mB);
        freeMatrix(A, nA);
        freeMatrix(B, nB);
    }

    if (atoi(argv[1]) == 1 && result != NULL) {
        if (op == 'T') {
            printMatrix(result, mA, nA);
        } else if (op == 's') {
            printMatrix(result, nA, 1);
        } else {
            printMatrix(result, nA, mB);
        }
    }

    if (result != NULL) {
        if (op == 'T') {
            freeMatrix(result, mA);
        } else {
            freeMatrix(result, nA);
        }
        result = NULL;
    }
    return 0;
}
