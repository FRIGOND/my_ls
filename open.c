/*
** EPITECH PROJECT, 2026
** opendir
** File description:
** opendir
*/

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

static void printdos(data_t *all_data)
{
    if (all_data->is_print_directory_different == 1){
        if (all_data->how_much_directory_print != 0)
            my_putchar('\n');
        my_putstr(all_data->arg);
        my_putstr(":\n");
    }
    all_data->how_much_directory_print++;
}

static void create_new_in_display_clist(data_t *all_data)
{
    list_display_t *file_info_display_clist;

    file_info_display_clist = malloc(sizeof(list_display_t));
    file_info_display_clist->path = all_data->arg;
    file_info_display_clist->name = all_data->arg;
    file_info_display_clist->info_stat = all_data->info_stat;
    file_info_display_clist->next = NULL;
    add_element_in_clist(&all_data->list_display, file_info_display_clist);
}

void open(data_t *all_data)
{
    if (stat(all_data->arg, &all_data->info_stat) == -1){
        if (all_data->tour == 0)
            perror(all_data->arg);
        all_data->error = 84;
        return;
    }
    if (S_ISDIR(all_data->info_stat.st_mode)){
        if (all_data->flag_d == 1 && all_data->tour == 0)
            create_new_in_display_clist(all_data);
        if (all_data->flag_d == 0 && all_data->tour == 1){
            printdos(all_data);
            open_dir(all_data);
        }
    } else if (all_data->tour == 0){
        create_new_in_display_clist(all_data);
    }
}
