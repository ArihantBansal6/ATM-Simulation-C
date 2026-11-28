# ATM Simulation

A console-based ATM simulation developed in **C** as part of the C Programming course.

## Features
- PIN-based login with up to three attempts
- Balance enquiry
- Cash withdrawal and deposit
- Mini statement / transaction history
- PIN change
- File-based storage for PIN, balance, and transactions

## Project Files
- `main.c` - main C source code
- `pin.txt` - stores the current PIN (default: `1234`)
- `balance.txt` - stores the current balance (default: `5000.00`)
- `transactions.txt` - stores deposit and withdrawal history
- `Project_Report.pdf` - project documentation

## How to Compile and Run

### GCC
```bash
gcc main.c -o atm
```

On Windows:
```bash
atm.exe
```

On Linux/macOS:
```bash
./atm
```

## Concepts Used
C functions, file handling, conditional statements, loops, switch-case, and basic input/output.

## Course
C Programming - Semester 1
