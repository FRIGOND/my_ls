/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** declare all public function and structure
*/

#ifndef MY_H_
    #define MY_H_

    #include <dirent.h>
    #include <grp.h>
    #include <pwd.h>
    #include <stddef.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <sys/types.h>
    #include <sys/stat.h>
    #include <time.h>
    #include <unistd.h>
    #include <sys/sysmacros.h>

typedef struct chained_list_r {
    char *name;
    struct chained_list_r *next;
} list_directory_t;

typedef struct chained_list_display {
    char *name;
    char *path;
    struct stat info_stat;
    struct chained_list_display *next;
} list_display_t;

typedef struct data_print {
    int flag_a;
    int flag_l;
    int flag_r;
    int flag_d;
    int flag_t;
    int nb_flag;
    int tour;
    int is_print_directory_different;
    int how_much_directory_print;
    struct stat info_stat;
    int error;
    char *arg;
    list_directory_t *list_dir;
    struct dirent *info_dir;
    int in_recursivity;
    list_display_t *list_display;
} data_t;

void open_dir(data_t *all_data);
void my_putstr(char const *str);
void my_putchar(char c);
int my_strlen(char const *str);
void recursive_tag_option(data_t *all_data);
void recursivity_for_subfolder(data_t *all_data);
char *createpath(data_t *all_data);
void add_element_in_clist(list_display_t **list_dest,
    list_display_t *list_to_copy);
void open(data_t *all_data);
void my_strcpy(char **dest, char const *src);
void display(data_t *all_data);
void display_classic(data_t *all_data);
void sort_for_display_tflag(data_t *all_data);
void clear_list_display(list_display_t **list_to_clear);
void clear_noeud_list_display(list_display_t *maillon_to_clear);
void sort_for_display_tflag(data_t *all_data);
void delete_element_in_clist(list_display_t **list, list_display_t *element);
int my_strcmp(char const *s1, char const *s2);
void next_noeud(data_t *all_data);
int my_put_nbr(int nb);
void display_lflag(data_t *all_data);
int my_strstrlen(char **str);
void sort_for_display_alphabetical(data_t *all_data);

#endif
