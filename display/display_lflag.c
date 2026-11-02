/*
** EPITECH PROJECT, 2026
** display
** File description:
** start display with the chained list
*/

#include <stddef.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include "my.h"
#include <stdio.h>
#include <stdlib.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

static void print_type(data_t *all_data)
{
    if (S_ISDIR(all_data->list_display->info_stat.st_mode))
        my_putchar('d');
    else if (S_ISREG(all_data->list_display->info_stat.st_mode))
        my_putchar('-');
    else if (S_ISLNK(all_data->list_display->info_stat.st_mode))
        my_putchar('l');
    else if (S_ISCHR(all_data->list_display->info_stat.st_mode))
        my_putchar('c');
    else if (S_ISBLK(all_data->list_display->info_stat.st_mode))
        my_putchar('b');
    else if (S_ISFIFO(all_data->list_display->info_stat.st_mode))
        my_putchar('p');
    else if (S_ISSOCK(all_data->list_display->info_stat.st_mode))
        my_putchar('s');
    else
        my_putchar('?');
}

static void print_perm(data_t *all_data)
{
    print_type(all_data);
    int perm_list_check[9] = {
        S_IRUSR, S_IWUSR, S_IXUSR,
        S_IRGRP, S_IWGRP, S_IXGRP,
        S_IROTH, S_IWOTH, S_IXOTH
    };
    char *letter = "rwxrwxrwx";
    for (int i = 0; i < 9; i++){
        if (all_data->list_display->info_stat.st_mode & perm_list_check[i])
            my_putchar(letter[i]);
        else
            my_putchar('-');
    }
}

static void print_time(data_t *all_data)
{
    long diff = time(NULL) - all_data->list_display->info_stat.st_mtime;
    char *time_char = ctime(&all_data->list_display->info_stat.st_mtime);

    if (diff > 15768000){
        for (int i = 4; i <= 10; i++){
            my_putchar(time_char[i]);
        }
        for (int i = 19; i <= 23; i++){
            my_putchar(time_char[i]);
        }
    } else {
        for (int i = 4; i <= 15; i++){
            my_putchar(time_char[i]);
        }
    }
}

static void print_line(data_t *all_data)
{
    print_perm(all_data);
    my_putchar(' ');
    my_put_nbr(all_data->list_display->info_stat.st_nlink);
    my_putchar(' ');
    my_putstr(getpwuid(all_data->list_display->info_stat.st_uid)->pw_name);
    my_putchar(' ');
    my_putstr(getgrgid(all_data->list_display->info_stat.st_gid)->gr_name);
    my_putchar(' ');
    my_put_nbr(all_data->list_display->info_stat.st_size);
    my_putchar(' ');
    print_time(all_data);
    my_putchar(' ');
    my_putstr(all_data->list_display->name);
}

void print_total_octet(data_t *all_data)
{
    long long total = 0;
    list_display_t *parcours = all_data->list_display;

    while (parcours != NULL){
        total += parcours->info_stat.st_blocks;
        parcours = parcours->next;
    }
    total /= 2;
    my_putstr("total ");
    my_put_nbr(total);
    my_putchar('\n');
}

void display_lflag(data_t *all_data)
{
    int i = 0;

    if (all_data->list_display != NULL && all_data->tour == 1)
        print_total_octet(all_data);
    while (all_data->list_display != NULL){
        if (i != 0)
            my_putchar('\n');
        print_line(all_data);
        next_noeud(all_data);
        i++;
    }
    if (i != 0)
        my_putchar('\n');
}
