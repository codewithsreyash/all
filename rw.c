#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define READERS 5
#define WRITERS 3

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

void *writer(void *arg)
{
    int id = *(int *)arg;

    pthread_mutex_lock(&mutex);
    waiting_writers++;
    while (active_writer || read_count > 0)
    {
        pthread_cond_wait(&condition, &mutex);
    }
    waiting_writers--;
    active_writer = 1;
    pthread_mutex_unlock(&mutex);

    sem_wait(&resource);
    shared_data++;
    printf("Writer %d is writing shared_data = %d\n", id, shared_data);
    usleep(150000);
    sem_post(&resource);

    pthread_mutex_lock(&mutex);
    active_writer = 0;
    pthread_cond_broadcast(&condition);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(void)
{
    pthread_t readers[READERS];
    pthread_t writers[WRITERS];
    int reader_ids[READERS];
    int writer_ids[WRITERS];

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&condition, NULL);
    sem_init(&resource, 0, 1);

    printf("Reader-Writer Synchronization\n");
    printf("Creating %d reader threads and %d writer threads...\n\n",
           READERS, WRITERS);

        for (int i = 0; i < READERS; i++)
    {
        reader_ids[i] = i + 1;
        if (pthread_create(&readers[i], NULL, reader, &reader_ids[i]) != 0)
        {
            perror("pthread_create reader");
            exit(EXIT_FAILURE);
        }
    }

        for (int i = 0; i < WRITERS; i++)
    {
        writer_ids[i] = i + 1;
        if (pthread_create(&writers[i], NULL, writer, &writer_ids[i]) != 0)
        {
            perror("pthread_create writer");
            exit(EXIT_FAILURE);
        }
    }

        for (int i = 0; i < READERS; i++)
    {
        pthread_join(readers[i], NULL);
    }

        for (int i = 0; i < WRITERS; i++)
    {
        pthread_join(writers[i], NULL);
    }

        sem_destroy(&resource);
    pthread_cond_destroy(&condition);
    pthread_mutex_destroy(&mutex);

    printf("\nAll reader and writer threads completed.\n");
    return 0;
}
