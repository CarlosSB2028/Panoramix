/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** druid
*/
#include "../include/structures.h"
#include <pthread.h>

int druid_stop(druid_t *druid)
{
    shared_data_t *shared = druid->shared;

    printf("Druid: I'm out of viscum. I'm going back to... zZz\n");
    pthread_mutex_lock(&shared->mutex);
    shared->nb_refills = 0;  // Ensure no further refills are triggered
    pthread_mutex_unlock(&shared->mutex);
    for (int i = 0; i < shared->villager_waiting; i++)
        sem_post(&shared->pot_full_sem);
    return 0;
}

int druid_refill(druid_t *druid)
{
    shared_data_t *shared = druid->shared;

    sem_wait(&shared->druid_sem);
    pthread_mutex_lock(&shared->mutex);
    if (shared->nb_refills == 0) {
        pthread_mutex_unlock(&shared->mutex);
        return druid_stop(druid);
    }
    shared->nb_refills--;
    printf("Druid: Ah! Yes, yes, I'm awake! Working on it! ");
    printf("Beware I can only make %d more refills after this one.\n",
        shared->nb_refills);
    shared->servings_left = shared->pot_size;
    pthread_mutex_unlock(&shared->mutex);
    sem_post(&shared->pot_full_sem);
    return 0;
}

void *druid_routine(void *arg)
{
    druid_t *druid = (druid_t *)arg;

    printf("Druid: I'm ready... but sleepy...\n");
    while (1) {
        pthread_mutex_lock(&druid->shared->mutex);
        if (druid->shared->nb_refills == 0) {
            pthread_mutex_unlock(&druid->shared->mutex);
            break;
        }
        pthread_mutex_unlock(&druid->shared->mutex);
        druid_refill(druid);
    }
    druid_stop(druid);
    return NULL;
}
