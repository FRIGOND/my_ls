/*
** EPITECH PROJECT, 2026
** function for printf
** File description:
** basic function for printf
*/

#include <unistd.h>
#include <stddef.h>
#include <stdlib.h>
#include <dirent.h>
#include <stdio.h>
#include "my.h"

void my_putchar(char c)
{
    write(1, &c, 1);
}

void my_putstr(char const *str)
{
    int i = 0;

    if (str == NULL)
        return;
    while (str[i] != '\0') {
        my_putchar(str[i]);
        i++;
    }
}

int my_strlen(char const *str)
{
    int i;

    i = 0;
    while (*str != '\0') {
        i++;
        str++;
    }
    return i;
}

void my_strcpy(char **dest, char const *src)
{
    int i = 0;

    (*dest) = malloc(sizeof(char) * (my_strlen(src) + 1));
    while (src[i] != '\0') {
        (*dest)[i] = src[i];
        i++;
    }
    (*dest)[i] = '\0';
}

char *createpath(data_t *all_data)
{
    int c = my_strlen(all_data->info_dir->d_name)
        + my_strlen(all_data->arg) + 2;
    char *path = malloc(sizeof(char) * c);
    int i = 0;
    int i2 = 0;

    while (all_data->arg[i] != '\0'){
        path[i] = all_data->arg[i];
        i++;
    }
    path[i] = '/';
    i++;
    while (all_data->info_dir->d_name[i2]) {
        path[i] = all_data->info_dir->d_name[i2];
        i2++;
        i++;
    }
    path[i] = '\0';
    return path;
}

int my_strcmp(char const *s1, char const *s2)
{
    int i = 0;
    int checker = 0;

    while ((checker == 0) && (s1[i] != '\0' || s2[i] != '\0')){
        if (s1[i] != s2[i]){
            checker = 1;
            break;
        }
        i++;
    }
    if (checker == 0){
        return 0;
    } else {
        return (s1[i] - s2[i]);
    }
}
