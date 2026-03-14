#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 200

int A[SIZE][SIZE];
int B[SIZE][SIZE];
int C[SIZE][SIZE];

int num_threads;

void* multiply(void* arg)
{
    int thread_id = *(int*)arg;

    int rows_per_thread = SIZE / num_threads;
    int start = thread_id * rows_per_thread;
    int end = start + rows_per_thread;

    if(thread_id == num_threads - 1)
        end = SIZE;

    for(int i = start; i < end; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            C[i][j] = 0;

            for(int k = 0; k < SIZE; k++)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return NULL;
}

int main()
{
    pthread_t threads[4];
    int id[4];

    clock_t start, end;

    printf("\nEnter number of threads (1-4): ");
    scanf("%d", &num_threads);

    // Initialize matrices with random values
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            A[i][j] = rand() % 10;
            B[i][j] = rand() % 10;
        }
    }

    start = clock();

    for(int i = 0; i < num_threads; i++)
    {
        id[i] = i;
        pthread_create(&threads[i], NULL, multiply, &id[i]);
    }

    for(int i = 0; i < num_threads; i++)
    {
        pthread_join(threads[i], NULL);
    }

    end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nMatrix multiplication completed.\n");
    printf("Execution Time: %f seconds\n\n", time_taken);

    return 0;
}