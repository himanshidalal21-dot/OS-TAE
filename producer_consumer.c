#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define BUFFER_SIZE 5
#define ITEMS 100000

int buffer[BUFFER_SIZE];
int count = 0;

int producers, consumers;

pthread_mutex_t mutex;

void* producer(void* arg)
{
    for(int i = 0; i < ITEMS; i++)
    {
        int item = rand() % 100;

        pthread_mutex_lock(&mutex);

        if(count < BUFFER_SIZE)
        {
            buffer[count++] = item;
        }

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

void* consumer(void* arg)
{
    for(int i = 0; i < ITEMS; i++)
    {
        pthread_mutex_lock(&mutex);

        if(count > 0)
        {
            int item = buffer[--count];
        }

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main()
{
    pthread_t p[4], c[4];

    clock_t start, end;

    pthread_mutex_init(&mutex, NULL);

    printf("\nEnter number of producer threads (1-4): ");
    scanf("%d", &producers);

    printf("Enter number of consumer threads (1-4): ");
    scanf("%d", &consumers);

    start = clock();

    for(int i = 0; i < producers; i++)
        pthread_create(&p[i], NULL, producer, NULL);

    for(int i = 0; i < consumers; i++)
        pthread_create(&c[i], NULL, consumer, NULL);

    for(int i = 0; i < producers; i++)
        pthread_join(p[i], NULL);

    for(int i = 0; i < consumers; i++)
        pthread_join(c[i], NULL);

    end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nExecution Time: %f seconds\n\n", time_taken);

    pthread_mutex_destroy(&mutex);

    return 0;
}