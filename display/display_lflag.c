/*
** EPITECH PROJECT, 2026
** display
** File description:
** start display with the chained list
*/

#include <stddef.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include "my.h"
#include <stdio.h>
#include <stdlib.h>

char *create_line(data_t *all_data)
{
    char *perm = ;
    int nb_link = all_data->list_display->info_stat.st_nlink;
    char *owner = getpwuid(all_data->list_display->info_stat.st_uid);
    char *group = getgrgid(all_data->list_display->info_stat.st_gid);
    int size = all_data->list_display->info_stat.st_size;
    char *date_modif = all_data->list_display->info_stat.st_mtim ;
    char *name = all_data->list_display->name;
}

void print_total_octet(data_t *all_data)
{
    long long total = 0;
    list_display_t *parcours = all_data->list_display;

    while(parcours != NULL){
        total += parcours->info_stat.st_blocks;
        parcours = parcours->next;
    }
    total /= 2;
    my_putstr("total ");
    my_put_nbr(total);
    my_putchar('\n');
}

void display_lflag(data_t *all_data)
{
    int i = 0;
    char *line;

    if (all_data->list_display != NULL)
        print_total_octet(all_data);
    while (all_data->list_display != NULL){
        if (i != 0)
            my_putchar('\n');
        line = create_line(all_data);
        my_putstr(line);
        free(line);
        next_noeud(all_data);
        i++;
    }
    if (i != 0)
        my_putchar('\n');
}