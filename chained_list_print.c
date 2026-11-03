/*
** EPITECH PROJECT, 2026
** chained list for display
** File description:
** function for chained list to display data
*/

#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "my.h"

void add_element_in_clist(list_display_t **list_dest,
    list_display_t *list_to_copy)
{
    list_display_t *searchlast = (*list_dest);

    if ((*list_dest) == NULL){
        (*list_dest) = list_to_copy;
    } else {
        while (searchlast->next != NULL){
            searchlast = searchlast->next;
        }
        searchlast->next = list_to_copy;
    }
}

void clear_noeud_list_display(list_display_t *maillon_to_clear)
{
    if (maillon_to_clear->name != maillon_to_clear->path){
        free(maillon_to_clear->path);
        free(maillon_to_clear->name);
    }
    free(maillon_to_clear);
}

void clear_list_display(list_display_t **list_to_clear)
{
    list_display_t *list_parcours = (*list_to_clear);

    while ((*list_to_clear) != NULL){
        list_parcours = (*list_to_clear);
        while (list_parcours->next->next != NULL){
            list_parcours = list_parcours->next;
        }
        clear_noeud_list_display(list_parcours->next);
        list_parcours->next = NULL;
    }
}

void delete_element_in_clist(list_display_t **list, list_display_t *element)
{
    list_display_t *before_element = (*list);
    list_display_t *stock_element;

    if (before_element == element){
        (*list) = before_element->next;
        return;
    }
    while (before_element->next != element) {
        before_element = before_element->next;
    }
    stock_element = before_element->next;
    before_element->next = stock_element->next;
}

static list_display_t *copy_noeud(data_t *all_data)
{
    list_display_t *new_full_list = malloc(sizeof(list_display_t));

    new_full_list->info_stat =
        all_data->list_display->info_stat; //check si vrm copier
    if (all_data->list_display->path == all_data->list_display->name) {
        new_full_list->path = all_data->list_display->name;
        new_full_list->name = all_data->list_display->name;
    } else {
        my_strcpy(&new_full_list->path, all_data->list_display->name);
    }
    new_full_list->next = all_data->list_display->next;
    return new_full_list;
}
