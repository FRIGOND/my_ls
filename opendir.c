/*
** EPITECH PROJECT, 2026
** opendir
** File description:
** opendir
*/

#include <dirent.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "my.h"

static void dir_create_maillon_for_display(data_t *all_data)
{
    list_display_t *file_info_display_clist;

    file_info_display_clist = malloc(sizeof(list_display_t));
    my_strcpy(&file_info_display_clist->name,
        all_data->info_dir->d_name);
    file_info_display_clist->path = createpath(all_data);
    lstat(file_info_display_clist->path,
        &file_info_display_clist->info_stat);
    file_info_display_clist->next = NULL;
    add_element_in_clist(&all_data->list_display,
        file_info_display_clist);
    recursive_tag_option(all_data);
}

void open_dir(data_t *all_data)
{
    DIR *dir = opendir(all_data->arg);

    if (dir == NULL){
        perror(all_data->arg);
        all_data->error = 84;
        return;
    }
    all_data->info_dir = readdir(dir);
    while (all_data->info_dir != NULL){
        if ((all_data->info_dir->d_name)[0] != '.' || all_data->flag_a == 1){
            dir_create_maillon_for_display(all_data);
        }
        all_data->info_dir = readdir(dir);
    }
    closedir(dir);
}
