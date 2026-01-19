# Matrix Multiplication Program - Compilation Guide

## Program Overview
This C program multiplies two 1024x1024 float matrices and measures the execution time using the `clock_gettime()` function from `<time.h>`.

## Features
- Matrix size: 1024 x 1024 (N >= 1024 as required)
- Data type: float
- Time measurement: Uses CLOCK_MONOTONIC for accurate timing
- Memory: Dynamically allocated (1024 x 1024 x 3 floats ≈ 12 MB)

## Compilation Instructions

### 1. Generate Preprocessed File (.i)
The .i file contains the source code after preprocessing (macro expansion, header inclusion):
```bash
gcc -E time-measure.c -o time-measure.i
```

### 2. Generate Assembly Code (.s)
The .s file contains the assembly code generated from the C source:
```bash
gcc -S time-measure.c
```
This creates `time-measure.s`

### 3. Compile to Object File (.o)
```bash
gcc -c time-measure.c
```

### 4. Create Executable Binary
```bash
gcc -o time-measure time-measure.c -lm
```
(The `-lm` flag links the math library)

### 5. Run with time command
```bash
time ./time-measure
```

## Complete Compilation Steps (Windows/MinGW)

If using MinGW on Windows:
```bash
# Generate preprocessed file
gcc -E time-measure.c -o time-measure.i

# Generate assembly file
gcc -S time-measure.c

# Compile to executable
gcc -o time-measure.exe time-measure.c

# Run with timing
time time-measure.exe
```

## Files Generated
- `time-measure.i` - Preprocessed source (includes all headers, expanded macros)
- `time-measure.s` - Assembly code
- `time-measure.o` - Object file
- `time-measure.exe` (or `time-measure`) - Executable binary

## Expected Output
The program will display:
- Matrix size
- Total number of multiplications (N³)
- Elapsed time in nanoseconds, milliseconds, and seconds
- First 5x5 elements of the result matrix for verification

## Performance Notes
- For N=1024: ~1 billion floating-point operations
- Execution time typically ranges from 5-30 seconds depending on processor
- Using `CLOCK_MONOTONIC` provides accurate, monotonic timing
- The `time` command also shows system and user CPU time
