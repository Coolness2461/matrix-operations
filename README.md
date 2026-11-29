# Matrix Operations & Linear Systems

A C implementation of fundamental matrix operations and linear system solving.
The goal of this code is to perform simple operations on 2 Matrices. 
The code creates 2 matrices (Matrix A and Matrix B) with dimensions nxm. 
To uniquely identify such dimensions we will use nA and mA for the rows and columns of A respectively, nB and mB for the rows and columns of B respectively. 
We will call such matrices nAxmA for matrix A and nBxmB for matrix B. 

## Features

- Matrix addition and subtraction
- Matrix multiplication
- Matrix transposition
- Solving systems of linear equations using Gaussian elimination
- Dynamic memory allocation for matrix storage

## Usage

The input is of the form:
`./operations <print_flag> <operation> <Matrix dimensions>`

`<print_flag>` takes input 0 or 1. Typing 0 will do the computation but not print in the terminal while 1 will do the computation and print the matrix(es) and the corresponding solution.

`<operation>` has 5 different inputs. `+`, `-`, `\*`, `T`, `s` (More details about each below)

`<Matrix dimensions>` takes input for nA mA nB mB provided each is a value >0 (If using operation T you will only need to input for nA mA and not nB mB)

## Operations

`+`: This is the addition operation. To start, each matrix must have the same number of rows
and columns (nA = nB and mA = mB). The operation will then add each matrix index
together in the from A[ i ][ j ] + B[ i ][ j ] for the ith row and jth column of A and B.

Example input: `./operations 1 + 3 2 3 2` or `./operations 0 + 10 10 10 10`

`-`: This is the subtraction operation. To start, each matrix must have the same number of
rows and columns (nA = nB and mA = mB). The operation will then subtract each matrix
index together in the from A[ i ][ j ] - B[ i ][ j ] for the ith row and jth column of A and B.

Example input: `./operations 1 - 3 2 3 2` or `./operations 0 - 10 10 10 10`

`*`: This is the multiplication operation. To start, the number of columns in A must equal the
number of rows in B (mA = nB). The operation will then multiply A and B together to
form a nAxmB matrix.

Example input: `./operations 1 \* 2 3 3 1` or `./operations 0 \* 10 10 10 10`

`T`: This is the transpose operation. To start, you only need to input for nA and mA as matrix B
is not needed here. The operation will then swap the row and column index for each
element in matrix A. In short you get A[ i ][ j ] --> A[ j ][ i ].

Example input: `./operations 1 T 3 2` or `./operations 0 T 10 10`

`S`: This is the solve operation which solves matrices of the form Ax=B. To start, the columns
of B must be equal to 1 (mB = 1). As well, A and B must have the same number of rows (nA =
nB) and A must be a nxn (square) matrix for this code to work as it only considers cases where
1 real solution exists. The resulting output is the solution matrix x which
has dimension nAx1.

Example input: `./operations 1 s 3 3 3 1` or `./operations 0 s 10 10 10 1`

## Implementation

Matrix operations are implemented manually without relying on external mathematical libraries.

Gaussian elimination is used to solve systems of linear equations in the form Ax = B.

Both matrices A and B are filled with random numbers between -10 and 10.

## Compilation

Compile the source files using a C compiler such as GCC.
- While in the correct directory with all the necessary files use the command line
- `gcc <flags> -o operations main.c utility.c operations.c`
- Run using Input from the Usage section

Makefile will make this automated with command make.
- While in the correct directory with all the necessary files use the command line
- `make`
- All files should compile on their own and run the same way described in Usage
