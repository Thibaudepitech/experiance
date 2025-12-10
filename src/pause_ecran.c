/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

void pause_ecran() {
    printf("\nAppuyez sur Entrée pour continuer...");
    char c;
    while ((c = getchar()) != '\n' && c != EOF);
}
