/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** structures
*/

#ifndef STRUCTURES_H_
    #define STRUCTURES_H_
    #include <pthread.h> // Remplacement de threads.h par pthread.h
    #include <semaphore.h>
    #include <stdio.h>

typedef struct shared_data_s {
    int servings_left;
    int pot_size;
    int nb_refills;
    int villager_waiting;
    pthread_mutex_t mutex; // Remplacement de mtx_t par pthread_mutex_t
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

void *villager_routine(void *arg);
void *druid_routine(void *arg);

#endif /* !STRUCTURES_H_ */
