/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** villager
*/
#include "../include/structures.h"
#include <pthread.h>

int villager_stop(villager_t *villager)
{
    printf("Villager %d: I'm going to sleep now.\n", villager->id);
    return 1;
}

int villager_refill(villager_t *villager)
{
    shared_data_t *shared = villager->shared;

    pthread_mutex_lock(&shared->mutex);
    if (shared->nb_refills == 0) {
        pthread_mutex_unlock(&shared->mutex);
        return villager_stop(villager);
    }
    printf("Villager %d: Hey Pano wake up! We need more potion.\n",
        villager->id);
    pthread_mutex_unlock(&shared->mutex);
    sem_post(&shared->druid_sem);
    sem_wait(&shared->pot_full_sem);
    return 0;
}

int villager_fight(villager_t *villager)
{
    if (villager->nb_fights == 0)
        return villager_stop(villager);
    printf("Villager %d: Take that roman scum ! Only %d left.\n",
        villager->id, villager->nb_fights);
    villager->nb_fights--;
    return 0;
}

int villager_drink(villager_t *villager)
{
    shared_data_t *shared = villager->shared;

    pthread_mutex_lock(&shared->mutex);
    if (shared->servings_left > 0) {
        shared->servings_left--;
        printf("Villager %d: I need a drink... I see %d servings left.\n",
            villager->id, shared->servings_left);
        pthread_mutex_unlock(&shared->mutex);
        villager_fight(villager);
    } else {
        pthread_mutex_unlock(&shared->mutex);
        villager_refill(villager);
    }
    return 0;
}

void *villager_routine(void *arg)
{
    villager_t *villager = (villager_t *)arg;

    printf("Villager %d: Going into battle!\n", villager->id);
    while (villager->nb_fights > 0) {
        villager_drink(villager);
    }
    villager_stop(villager);
    return NULL;
}
