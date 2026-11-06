/*
** EPITECH PROJECT, 2026
** display
** File description:
** start display with the chained list
*/

#include "../my.h"

void display(data_t *all_data)
{
    sort_for_display_alphabetical(all_data);
    if (all_data->list_display != NULL)
        all_data->how_much_directory_print++;
    if (all_data->flag_t == 1)
        sort_for_display_tflag(all_data);
    if (all_data->flag_l == 0)
        display_classic(all_data);
    else {
        display_lflag(all_data);
    }
}
