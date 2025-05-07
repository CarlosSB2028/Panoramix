/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** structures
*/

#ifndef STRUCTURES_H_
    #define STRUCTURES_H_
    #include <threads.h>
    #include <semaphore.h>
    #include <stdio.h>

typedef struct shared_data_s {
    int servings_left;
    int pot_size;
    int nb_refills;
    int villager_waiting;
    mtx_t mutex;
    sem_t druid_sem;
    sem_t pot_full_sem;
} shared_data_t;

typedef struct villager_s {
    int id;
    int nb_fights;
    shared_data_t *shared;
} villager_t;

typedef struct druid_s {
    shared_data_t *shared;
} druid_t;

int villager_routine(void *arg);
int druid_routine(void *arg);

#endif /* !STRUCTURES_H_ */
