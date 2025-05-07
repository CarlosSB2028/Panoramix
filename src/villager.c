/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** villager
*/
#include "../include/structures.h"

int villager_stop(villager_t *villager)
{
    printf("Villager %d: I'm going to sleep now.\n", villager->id);
    mtx_unlock(&villager->shared->mutex);
    return 1;
}

int villager_refill(villager_t *villager)
{
    shared_data_t *shared = villager->shared;

    printf("Villager %d: Hey Pano wake up! We need more potion.\n",
        villager->id);
    if (shared->nb_refills == 0)
        return villager_stop(villager);
    shared->nb_refills--;
    shared->servings_left = shared->pot_size;
    mtx_unlock(&villager->shared->mutex);
    return 0;
}

int villager_fight(villager_t *villager)
{
    if (villager->nb_fights == 0)
        return villager_stop(villager);
    printf("Villager %d: Take that roman scum ! Only %d left.\n",
        villager->id, villager->nb_fights);
    villager->nb_fights--;
    mtx_unlock(&villager->shared->mutex);
    return 0;
}

int villager_drink(villager_t *villager)
{
    int servings = villager->shared->servings_left;

    printf("Villager %d: I need a drink... I see %d servings left.\n",
        villager->id, servings);
    if (servings > 0) {
        villager->shared->servings_left--;
        villager_fight(villager);
    } else {
        villager_refill(villager);
    }
    return 0;
}

int villager_routine(void *arg)
{
    villager_t *villager = (villager_t *)arg;

    printf("Villager %d: Going into battle!\n", villager->id);
    while (villager->nb_fights > 0 && villager->shared->nb_refills > 0) {
        mtx_lock(&villager->shared->mutex);
        villager_drink(villager);
    }
    villager_stop(villager);
    return 0;
}
