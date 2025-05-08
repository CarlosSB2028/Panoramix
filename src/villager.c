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
    villager->shared->nb_villagers--;
    if (villager->shared->nb_villagers == 0)
        sem_post(&villager->shared->druid_sem);
    return 1;
}

int villager_refill(villager_t *villager)
{
    shared_data_t *shared = villager->shared;

    if (shared->nb_refills == 0) {
        pthread_mutex_unlock(&shared->mutex);
        return 1;
    }
    printf("Villager %d: Hey Pano wake up! We need more potion.\n",
        villager->id);
    sem_post(&shared->druid_sem);
    sem_wait(&shared->pot_full_sem);
    return 0;
}

int villager_fight(villager_t *villager)
{
    if (villager->nb_fights == 0)
        return 1;
    villager->nb_fights--;
    printf("Villager %d: Take that roman scum ! Only %d left.\n",
        villager->id, villager->nb_fights);
    return 0;
}

int villager_drink(villager_t *villager)
{
    shared_data_t *shared = villager->shared;

    pthread_mutex_lock(&shared->mutex);
    printf("Villager %d: I need a drink... I see %d servings left.\n",
        villager->id, shared->servings_left);
    if (shared->servings_left == 0) {
        if (villager_refill(villager) == 1) {
            pthread_mutex_unlock(&shared->mutex);
            return 1;
        }
    }
    pthread_mutex_unlock(&shared->mutex);
    shared->servings_left--;
    if (villager_fight(villager) == 1)
        return 1;
    return 0;
}

void *villager_routine(void *arg)
{
    villager_t *villager = (villager_t *)arg;

    printf("Villager %d: Going into battle!\n", villager->id);
    while (villager->nb_fights > 0) {
        if (villager_drink(villager) == 1)
            break;
    }
    villager_stop(villager);
    return NULL;
}
