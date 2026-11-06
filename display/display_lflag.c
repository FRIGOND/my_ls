/*
** EPITECH PROJECT, 2026
** display
** File description:
** start display with the chained list
*/

#include "../my.h"

static char what_type(data_t *all_data)
{
    if (S_ISDIR(all_data->list_display->info_stat.st_mode))
        return 'd';
    if (S_ISREG(all_data->list_display->info_stat.st_mode))
        return '-';
    if (S_ISLNK(all_data->list_display->info_stat.st_mode))
        return 'l';
    if (S_ISCHR(all_data->list_display->info_stat.st_mode))
        return 'c';
    if (S_ISBLK(all_data->list_display->info_stat.st_mode))
        return 'b';
    if (S_ISFIFO(all_data->list_display->info_stat.st_mode))
        return 'p';
    if (S_ISSOCK(all_data->list_display->info_stat.st_mode))
        return 's';
    return ('?');
}

static void special_perm(mode_t mode, int perm, int i)
{
    char letter = 's';
    int perm_special_check[3] = {S_ISUID, S_ISGID, S_ISVTX};

    if (i == 2)
        letter = 't';
    if (mode & perm){
        if (mode & perm_special_check[i])
            my_putchar(letter);
        else
            my_putchar('x');
    } else {
        if (mode & perm_special_check[i]) {
            letter = letter - 32;
            my_putchar(letter);
        } else
            my_putchar('-');
    }
}

static void print_perm(data_t *all_data)
{
    int perm_list_check[9] = {
        S_IRUSR, S_IWUSR, S_IXUSR,
        S_IRGRP, S_IWGRP, S_IXGRP,
        S_IROTH, S_IWOTH, S_IXOTH
    };
    char *letter = "rwxrwxrwx";

    my_putchar(what_type(all_data));
    for (int i = 0; i < 9; i++){
        if (i == 2 || i == 5 || i == 8){
            special_perm(all_data->list_display->info_stat.st_mode,
                perm_list_check[i], i / 3);
            continue;
        }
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

static void major_minor_display(data_t *all_data)
{
    my_put_nbr(gnu_dev_major(all_data->list_display->info_stat.st_rdev));
    my_putstr(", ");
    my_put_nbr(gnu_dev_minor(all_data->list_display->info_stat.st_rdev));
}

static void display_cible_lien(data_t *all_data)
{
    char buffer[5000];
    int len = readlink(all_data->list_display->path, buffer, 4998);

    if (len != -1){
        buffer[len] = '\0';
        my_putstr(" -> ");
        my_putstr(buffer);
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
    if (what_type(all_data) != 'c' && what_type(all_data) != 'b')
        my_put_nbr(all_data->list_display->info_stat.st_size);
    else
        major_minor_display(all_data);
    my_putchar(' ');
    print_time(all_data);
    my_putchar(' ');
    my_putstr(all_data->list_display->name);
    if (what_type(all_data) == 'l')
        display_cible_lien(all_data);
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
