/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** druid
*/
#include "../include/structures.h"

int druid_stop(druid_t *druid)
{
    shared_data_t *shared = druid->shared;

    printf("Druid: I'm out of viscum. I'm going back to... zZz\n");
    for (int i = 0; i < shared->villager_waiting; i++)
        sem_post(&shared->pot_full_sem);
    return 0;
}

int druid_refill(druid_t *druid)
{
    shared_data_t *shared = druid->shared;

    sem_wait(&shared->druid_sem);
    if (shared->nb_refills == 0)
        return druid_stop(druid);
    shared->nb_refills--;
    printf("Druid: Ah! Yes, yes, I'm awake! Working on it!");
    printf(" Beware I can only make %d more refills after this one.\n",
        shared->nb_refills);
    shared->servings_left = shared->pot_size;
    sem_post(&shared->pot_full_sem);
    return 0;
}

int druid_routine(void *arg)
{
    druid_t *druid = (druid_t *)arg;

    printf("Druid: I'm ready... but sleepy...\n");
    while (druid->shared->nb_refills > 0) {
        druid_refill(druid);
    }
    druid_stop(druid);
    return 0;
}
