/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** my ls in c main
*/

#include "my.h"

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

void flag_add_structure(int argc, char **argv, data_t *all_data)
{
    int i = 1;
    int i2;

    while (i < argc){
        i2 = 1;
        if (argv[i][0] == '-' && argv[i][i2] != '\0')
            all_data->nb_flag++;
        while (argv[i][0] == '-' && argv[i][i2] != '\0'){
            set_flag(argv[i][i2], all_data);
            i2++;
        }
        i++;
    }
}

char **no_arg_create_argv(void)
{
    char **new_argv = malloc(sizeof(char *) * 2);

    my_strcpy(&new_argv[0], ".");
    new_argv[1] = NULL;
    return new_argv;
}

char **noflag_argv(char **argv, data_t *all_data)
{
    int i = 1;
    int i2 = 0;
    char **new_argv = malloc(
        sizeof(char *) * (my_strstrlen(argv) - all_data->nb_flag + 1));

    while (i < my_strstrlen(argv)){
        if (argv[i][0] != '-' && argv[i][0] != '\0'){
            my_strcpy(&new_argv[i2], argv[i]);
            i2++;
        }
        i++;
    }
    new_argv[i2] = NULL;
    if (i2 == 0){
        free(new_argv);
        new_argv = no_arg_create_argv();
        all_data->zero_arg = 1;
    }
    return new_argv;
}

static void parcours_argv(int argc, char **argv, data_t *all_data)
{
    int i = 0;

    while (i < argc){
        all_data->arg = argv[i];
        open(all_data);
        i++;
    }
    display(all_data);
    all_data->tour = 1;
    i = 0;
    while (i < argc){
        all_data->arg = argv[i];
        open(all_data);
        display(all_data);
        recursivity_for_subfolder(all_data);
        i++;
    }
}

void free_new_argv(char ***argv)
{
    int i = 0;

    while ((*argv)[i] != NULL){
        free((*argv)[i]);
        i++;
    }
    free(*argv);
}

int main(int argc, char **argv)
{
    data_t all_data = {0};
    char **new_argv;
    int new_argc;

    flag_add_structure(argc, argv, &all_data);
    new_argv = noflag_argv(argv, &all_data);
    new_argc = my_strstrlen(new_argv);
    if (new_argc > 1 || (all_data.flag_r == 1 && all_data.flag_d == 0))
        all_data.is_print_directory_different = 1;
    parcours_argv(new_argc, new_argv, &all_data);
    free_new_argv(&new_argv);
    return all_data.error;
}
