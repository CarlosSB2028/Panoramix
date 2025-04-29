/*
** EPITECH PROJECT, 2025
** panoramix
** File description:
** main
*/

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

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

int main(int ac, char **av)
{
    if (check_args(ac, av) == 84)
        return 84;
    return 0;
}
