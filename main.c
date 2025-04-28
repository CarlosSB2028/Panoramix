/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** main
*/

#include <stdlib.h>
#include <stdio.h>

int check_args(int ac, char **av)
{
    if (ac != 5)
        return 84;
    for (int i = 1; av[i] != NULL; i++) {
        if (atoi(av[i]) <= 0)
            return 84;
    }
    return 0;
}

int main(int ac, char **av)
{
    if (check_args(ac, av) == 84)
        return 84;
    return 0;
}
