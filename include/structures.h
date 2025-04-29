/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** structures
*/

#ifndef STRUCTURES_H_
    #define STRUCTURES_H_
    #include <threads.h>

typedef struct villager_s {
    int id;
    int nb_fights;
    mtx_t *tasks_mutex;
} villager_t;

#endif /* !STRUCTURES_H_ */
