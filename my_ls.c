/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** my ls in c main
*/

#include <stddef.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include "my.h"
#include <stdio.h>
#include <stdlib.h>

static void set_flag(char c, data_t *all_data)
{
    switch (c) {
        case 'a':
            all_data->flag_a = 1;
            break;
        case 'l':
            all_data->flag_l = 1;
            break;
        case 'R':
            all_data->flag_r = 1;
            break;
        case 'd':
            all_data->flag_d = 1;
            break;
        case 't':
            all_data->flag_t = 1;
            break;
        default:
            write(2, "Error flag unknown\n", 19);
            exit(84);
    }
}

static int flag_add_structure(int argc, char **argv, data_t *all_data)
{
    int i = 1;
    int i2;

    while (i < argc && argv[i][0] == '-'){
        i2 = 1;
        while (argv[i][i2] != '\0'){
            set_flag(argv[i][i2], all_data);
            i2++;
        }
        i++;
    }
    return i;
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

static void parcours_argv(int argc, char **argv, data_t *all_data, int i_aftertag_copy)
{
    while (i_aftertag_copy < argc){ // Premier tour pour les fichier
        all_data->arg = argv[i_aftertag_copy];
        open(all_data);
        i_aftertag_copy++;
    }
    display(all_data);
    all_data->tour = 1;
    while (all_data->i_aftertag < argc){ // deuxieme tour pour les dossier
        all_data->arg = argv[all_data->i_aftertag];
        open(all_data);
        display(all_data);
        recursivity_for_subfolder(all_data);
        all_data->i_aftertag++;
    }
}

int main(int argc, char **argv)
{
    data_t all_data = {0};

    all_data.i_aftertag = flag_add_structure(argc, argv, &all_data);
    int i_aftertag_copy = all_data.i_aftertag;
    char *fake_argv[2] = {".", NULL};

    if (all_data.i_aftertag == argc){
        argv = fake_argv;
        argc = 1;
        i_aftertag_copy = all_data.i_aftertag = 0;
    }
    if ((all_data.i_aftertag < (argc - 1) || all_data.flag_r == 1)
        && all_data.flag_d == 0)
        all_data.is_print_directory_different = 1;
    parcours_argv(argc, argv, &all_data, i_aftertag_copy);
    return all_data.error;
}
