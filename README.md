# Multi-Variable Polynomial Operations System

A beginner-friendly C language mini project to perform basic operations on
two-variable polynomials using terms of the form `coefficient * x^a * y^b`.

## Features
- Display two polynomials
- Addition
- Subtraction (P1 - P2)
- Multiplication
- Combines like terms automatically

## Requirements
- A C compiler (GCC recommended)
- No external libraries

## How to run

### On a computer (GCC)
```bash
gcc main.c -o polynomial
./polynomial
```

### On Windows (MinGW)
```bash
gcc main.c -o polynomial.exe
polynomial.exe
```

### On Android
Use a C compiler app that supports GCC, create `main.c`, paste the code,
and tap Run.

## Input format
Enter each term as three integers:

`coefficient x_power y_power`

For example, `3 2 1` represents `3x^2y`.

## Sample input
Polynomial 1:
- `2 1 0` = 2x
- `3 0 1` = 3y

Polynomial 2:
- `1 1 0` = x
- `4 0 0` = 4

Then choose an operation from the menu.

## Notes
- Each input polynomial accepts up to 20 terms.
- Exponents should be non-negative integers.
- This is a simple console-based academic project.
