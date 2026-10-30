/*
** EPITECH PROJECT, 2026
** display_classic
** File description:
** start a classic display of ls without tag
*/

#include <stddef.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include "my.h"
#include <stdio.h>
#include <stdlib.h>

static void next_noeud(data_t *all_data)
{
    list_display_t *list_display_stock_next = all_data->list_display->next;
    clear_noeud_list_display(all_data->list_display);
    all_data->list_display = list_display_stock_next;
}

void display_classic(data_t *all_data)
{
    int i = 0;

    while (all_data->list_display != NULL){
        if (i != 0)
            my_putchar(' ');
        my_putstr(all_data->list_display->name);
        next_noeud(all_data);
        i++;
    }
    if (i != 0)
        my_putchar('\n');
}