/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** main
*/

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include "include/structures.h"

int help(int value)
{
    write(2, "USAGE: ./panoramix <nb_villagers> <pot_size> <nb_fights> <nb_ref"
        "ills>\n", 71);
    if (value == 1)
        write(2, "Values must be >0.\n", 20);
    return 84;
}

int check_args(int ac, char **av)
{
    if (ac != 5)
        return help(0);
    for (int i = 1; av[i] != NULL; i++) {
        if (atoi(av[i]) <= 0)
            return help(1);
    }
    return 0;
}

static int init(shared_data_t **shared, char **av)
{
    *shared = malloc(sizeof(shared_data_t));
    if (*shared == NULL)
        return 84;
    (*shared)->servings_left = atoi(av[2]);
    (*shared)->pot_size = atoi(av[2]);
    (*shared)->nb_refills = atoi(av[4]);
    (*shared)->villager_waiting = 0;
    (*shared)->nb_villagers = atoi(av[1]);
    pthread_mutex_init(&(*shared)->mutex, NULL);
    sem_init(&(*shared)->druid_sem, 0, 0);
    sem_init(&(*shared)->pot_full_sem, 0, 0);
    return 0;
}

static int init_villagers(villager_t ***villagers, char **av,
    shared_data_t *shared)
{
    int nb_villagers = atoi(av[1]);

    *villagers = malloc(sizeof(villager_t *) * (nb_villagers + 1));
    if (*villagers == NULL)
        return 84;
    for (int i = 0; i < nb_villagers; i++) {
        (*villagers)[i] = malloc(sizeof(villager_t));
        if ((*villagers)[i] == NULL)
            return 84;
        (*villagers)[i]->id = i;
        (*villagers)[i]->nb_fights = atoi(av[3]);
        (*villagers)[i]->shared = shared;
    }
    (*villagers)[nb_villagers] = NULL;
    return 0;
}

static int init_druid(druid_t **druid, shared_data_t *shared)
{
    *druid = malloc(sizeof(druid_t));
    if (*druid == NULL)
        return 84;
    (*druid)->shared = shared;
    return 0;
}

static void free_all(shared_data_t *shared, villager_t **villagers,
    druid_t *druid)
{
    pthread_mutex_destroy(&shared->mutex);
    sem_destroy(&shared->druid_sem);
    sem_destroy(&shared->pot_full_sem);
    free(shared);
    for (int i = 0; villagers[i] != NULL; i++)
        free(villagers[i]);
    free(villagers);
    free(druid);
}

static int threads_join(pthread_t *entities, int nb_entities, int return_value)
{
    for (int i = 0; i < nb_entities; i++)
        pthread_join(entities[i], NULL);
    return return_value;
}

static int create_threads(int nb_villagers, villager_t **villagers,
    druid_t *druid)
{
    pthread_t entities[nb_villagers + 1];

    if (pthread_create(&entities[0], NULL, druid_routine, druid) != 0)
        return threads_join(entities, 1, 84);
    sem_wait(&druid->shared->pot_full_sem);
    for (int i = 1; i <= nb_villagers; i++) {
        if (pthread_create(&entities[i], NULL, villager_routine,
            villagers[i - 1]) != 0)
            return threads_join(entities, i, 84);
    }
    threads_join(entities, nb_villagers + 1, 0);
    return 0;
}

int main(int ac, char **av)
{
    villager_t **villagers = NULL;
    shared_data_t *shared = NULL;
    druid_t *druid = NULL;

    if (check_args(ac, av) == 84 || init(&shared, av) == 84 ||
        init_villagers(&villagers, av, shared) == 84 ||
        init_druid(&druid, shared) == 84)
        return 84;
    if (create_threads(atoi(av[1]), villagers, druid) == 84) {
        free_all(shared, villagers, druid);
        return 84;
    }
    free_all(shared, villagers, druid);
    return 0;
}
