#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 94

// Shared array accessible by parent and child
unsigned long long fib[MAX];
int n;

// Child thread function
void *generate_fibonacci(void *arg)
{
    fib[0] = 0;

    if (n > 1)
    {
        fib[1] = 1;
    }

    for (int i = 2; i < n; i++)
    {
        fib[i] = fib[i - 1] + fib[i - 2];
    }

    pthread_exit(NULL);
}

int main(int argc, char *argv[])
{
    pthread_t child;

    // Check command-line input
    if (argc != 2)
    {
        printf("Usage: ./luis <number>\n");
        return 1;
    }

    // Convert command-line argument to integer
    n = atoi(argv[1]);

    if (n < 1 || n > MAX)
    {
        printf("Enter a number between 1 and %d.\n", MAX);
        return 1;
    }

    // Create child thread
    pthread_create(&child, NULL, generate_fibonacci, NULL);

    // Parent waits for child to finish
    pthread_join(child, NULL);

    // Parent prints the sequence
    printf("The sequence will be: ");

    for (int i = 0; i < n; i++)
    {
        printf("%llu ", fib[i]);
    }

    printf("\n");

    // Printing the element
    printf("The requested element will be: %llu\n", fib[n - 1]);

    return 0;
}