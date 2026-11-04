/*
** EPITECH PROJECT, 2026
** Recursivity chained list
** File description:
** function for the chained list for tag R
*/

#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "my.h"

static void add_normal_chained_list(data_t *all_data)
{
    list_directory_t *repertorystock;
    list_directory_t *searchlast;

    repertorystock = malloc(sizeof(list_directory_t));
    repertorystock->name = createpath(all_data);
    repertorystock->next = NULL;
    if (all_data->list_dir == NULL){
        all_data->list_dir = repertorystock;
    } else {
        searchlast = all_data->list_dir;
        while (searchlast->next != NULL){
            searchlast = searchlast->next;
        }
        searchlast->next = repertorystock;
    }
}

static void add_start2_chained_list(data_t *all_data)
{
    list_directory_t *repertorystock;

    repertorystock = malloc(sizeof(list_directory_t));
    repertorystock->name = createpath(all_data);
    repertorystock->next = all_data->list_dir->next;
    all_data->list_dir->next = repertorystock;
}

void recursive_tag_option(data_t *all_data)
{
    if (all_data->flag_r == 1 && all_data->info_dir->d_type == DT_DIR
        && my_strcmp(all_data->info_dir->d_name, ".") != 0
        && my_strcmp(all_data->info_dir->d_name, "..") != 0){
        if (all_data->in_recursivity == 0)
            add_normal_chained_list(all_data);
        else
            add_start2_chained_list(all_data);
    }
}

void recursivity_for_subfolder(data_t *all_data)
{
    list_directory_t *next;

    while (all_data->list_dir != NULL){
        all_data->in_recursivity = 1;
        all_data->arg = all_data->list_dir->name;
        open(all_data);
        display(all_data);
        next = all_data->list_dir->next;
        free(all_data->list_dir->name);
        free(all_data->list_dir);
        all_data->list_dir = next;
    }
    all_data->in_recursivity = 0;
}
