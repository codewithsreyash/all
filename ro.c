#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define READERS 5

int shared_data = 0;
int read_count = 0;
int waiting_writers = 0;
int active_writer = 0;

pthread_mutex_t mutex;
pthread_cond_t condition;
sem_t resource;

void *reader(void *arg)
{
    int id = *(int *)arg;

    pthread_mutex_lock(&mutex);
    while (active_writer || waiting_writers > 0)
    {
        pthread_cond_wait(&condition, &mutex);
    }
    read_count++;
    if (read_count == 1)
    {
        sem_wait(&resource);
    }
    pthread_mutex_unlock(&mutex);

    printf("Reader %d is reading shared_data = %d\n", id, shared_data);
    usleep(100000);

    pthread_mutex_lock(&mutex);
    read_count--;
    if (read_count == 0)
    {
        sem_post(&resource);
        pthread_cond_broadcast(&condition);
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(void)
{
    pthread_t readers[READERS];
    int reader_ids[READERS];

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&condition, NULL);
    sem_init(&resource, 0, 1);

    printf("Reader-Writer Synchronization (Readers Only)\n");
    printf("Creating %d reader threads...\n\n", READERS);

        for (int i = 0; i < READERS; i++)
    {
        reader_ids[i] = i + 1;
        if (pthread_create(&readers[i], NULL, reader, &reader_ids[i]) != 0)
        {
            perror("pthread_create reader");
            exit(EXIT_FAILURE);
        }
    }

        for (int i = 0; i < READERS; i++)
    {
        pthread_join(readers[i], NULL);
    }

        sem_destroy(&resource);
    pthread_cond_destroy(&condition);
    pthread_mutex_destroy(&mutex);

    printf("\nAll reader threads completed.\n");
    return 0;
}
