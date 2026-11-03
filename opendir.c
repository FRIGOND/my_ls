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

void open_dir(data_t *all_data)
{
    DIR *dir = opendir(all_data->arg);
    list_display_t *file_info_display_clist;

    if (dir == NULL){
        perror(all_data->arg);
        all_data->error = 84;
        return;
    }
    all_data->info_dir = readdir(dir);
    while (all_data->info_dir != NULL){
        if ((all_data->info_dir->d_name)[0] != '.' || all_data->flag_a == 1){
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
        all_data->info_dir = readdir(dir);
    }
    closedir(dir);
}
