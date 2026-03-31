/*
 * Project: Collatz Conjecture Implementation - Shared Memory Version
 * Authors: Kuan, Chin-Wei (官京緯)
 * Date: March 31, 2026
 */

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <string.h>

const char *name = "/collatz_shm";
const int SIZE = 4096;

int main(int argc, char *argv[]) {
    // Part 1: Validate input
    // Check if user enters exactly one argument
    if (argc != 2) {
        fprintf(stderr, "Please enter in the following format: %s <positive integer>\n", argv[0]);
        return 1;
    }

    // Convert the input string to an integer and validate it
    int n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Please enter a positive integer.\n");
        return 1;
    }

    // Part 2: IPC Setup
    int shm_fd = shm_open(name, O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd, SIZE);
    void *ptr = mmap(0, SIZE, PROT_WRITE | PROT_READ, MAP_SHARED, shm_fd, 0);

    // Part 3: Process Execution
    pid_t pid = fork();

    if (pid < 0) {  // Check if fork() was successful
        fprintf(stderr, "Fork failed.\n");
        return 1;
    }
    else if (pid == 0) {    // Child: Write sequence to shared memory
        char *shared_ptr = (char *)ptr;
        shared_ptr += sprintf(shared_ptr, "The Collatz sequence for %d is: ", n);

        while (n != 1) {    
            shared_ptr += sprintf(shared_ptr, "%d ", n);
            if (n % 2 == 0) n /= 2;
            else n = 3 * n + 1;
        }
        sprintf(shared_ptr, "1\n");
        exit(0); // Sequence completed. Exit the child process
    }
    else{   // Parent: Synchronize and output results
        wait(NULL);
        printf("%s", (char *)ptr);      // Print the Collatz sequence from shared memory

        // Clean up shared memory
        munmap(ptr, SIZE); // Unmap the shared memory
        close(shm_fd); // Close the shared memory file descriptor
        shm_unlink(name);  // Remove the shared memory object
    } 
    return 0;
}