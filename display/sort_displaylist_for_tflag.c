/*
** EPITECH PROJECT, 2026
** sort
** File description:
** sort the chained list to display
*/

#include <stddef.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include "../my.h"
#include <stdio.h>
#include <stdlib.h>

static void set_max(list_display_t *check, list_display_t **max)
{
    if (check->info_stat.st_mtime > (*max)->info_stat.st_mtime)
        (*max) = check;
}

void sort_for_display_tflag(data_t *all_data)
{
    list_display_t *list_final = NULL;
    list_display_t *parcours = all_data->list_display;
    list_display_t *parcours_for_max = all_data->list_display;
    list_display_t *parcoursmax = all_data->list_display;

    while (parcours != NULL){
        while (parcours_for_max != NULL){
            set_max(parcours_for_max, &parcoursmax);
            parcours_for_max = parcours_for_max->next;
        }
        delete_element_in_clist(&all_data->list_display, parcoursmax);
        parcoursmax->next = NULL;
        add_element_in_clist(&list_final, parcoursmax);
        parcours = all_data->list_display;
        parcours_for_max = parcours;
        parcoursmax = parcours;
    }
    all_data->list_display = list_final;
}
