# Collatz Conjecture with POSIX Shared Memory

## 1. Team Members and Responsibility
As this is an individual assignment, all tasks were performed by a single member:
* **Kuan, Chin-Wei (官京緯)**: 隨班附讀( ID: 114054811)

## 2. Project Overview

This project implements the Collatz conjecture algorithm in C, utilizing POSIX Shared Memory for Inter-Process Communication (IPC). Unlike the previous version where the child process directly printed results, this implementation allows the child process to write the generated sequence into a shared memory object. The parent process then reads and displays the sequence after the child terminates.

### Collatz Conjecture Logic
The Collatz conjecture concerns what happens when we take any positive integer n and apply the following algorithm:
* If n is even, n = n / 2
* If n is odd, n = 3 * n + 1

The conjecture states that all positive integers will eventually reach 1.

## 3. Features
* **Inter-Process Communication (IPC)**: Uses `shm_open`, `ftruncate`, and `mmap` to establish a shared memory region between parent and child.
* **Process Synchronization**: The parent process invokes `wait()` to ensure it only reads the shared memory after the child has completed the sequence.
* **Pointer Arithmetic**: Efficiently appends values to the shared memory buffer using moving pointers and `sprintf`.

## 4. Compilation and Configuration Instructions

### Environment
* **OS**: Developed on **macOS (Apple Silicon)**; compatible with Unix-like systems (Linux/BSD).
* **Requirements**:
  * `gcc` or `clang` compiler.
  * Real-time library (`-lrt`) (required for linking POSIX shared memory on Linux).

### Build the Project
Enter the project folder and use one of the following command to compile:
#### Method A. Using Makefile(Recommended):
```bash
make
```
#### Method B. Direclty command to complie
```bash
gcc collatz_shm.c -o collatz_shm -lrt   # Run on Linux
gcc collatz_shm.c -o collatz_shm        # Run on macOS
```

### Run the Program
Run the program by passing a positive integer as a command-line argument:
```bash
./collatz_shm 35
```

### Verification
When running `./collatz_shm 35`, the expected output:
```
The Collatz sequence for 35 is: 35 106 53 160 80 40 20 10 5 16 8 4 2 1
```

## 5. Test results
### a. Basic feature(Normal Case)
![alt text](<snapshot/01_basic feature.png>)
### b. Error handling: Missing Argument
![alt text](<snapshot/02_error handling_no integer.png>)
### c. Error handling: Non-postive integer
![alt text](<snapshot/03_error handling_not positive integer.png>)
## 6.File Structure
* `collatz_shm.c`: Core source code (POSIX Shared Memory & Collatz logic).
* `Makefile`: Automation script with -lrt flag for compilation.
* `README.md`: Project documentation.
* `snapshot/`: Directory containing execution screenshots.

---

**Author:** Kuan, Chin-Wei (官京緯)  
**Date:** March 31, 2026