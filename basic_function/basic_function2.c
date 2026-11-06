/*
** EPITECH PROJECT, 2026
** Task07
** File description:
** print any number with putchar
*/

#include "../my.h"

static void dire_tt(int n)
{
    int ns;
    int compteur;
    int diviseur;

    ns = n;
    compteur = 0;
    diviseur = 1;
    while (ns != 0) {
        compteur++;
        ns /= 10;
    }
    for (int i = 0; i < compteur - 1; i++) {
        diviseur *= 10;
    }
    while (diviseur > 0) {
        my_putchar((n / diviseur) + '0');
        n = n % diviseur;
        diviseur /= 10;
    }
}

int my_put_nbr(int nb)
{
    if (nb == -2147483648){
        my_putstr("-2147483648");
        return 0;
    }
    if (nb < 0) {
        nb = -nb;
        my_putchar('-');
        dire_tt(nb);
    } else if (nb == 0) {
        my_putchar('0');
    } else {
        dire_tt(nb);
    }
    return 0;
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

int my_strstrlen(char **str)
{
    int i;

    i = 0;
    while (str[i] != NULL) {
        i++;
    }
    return i;
}
