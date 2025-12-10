/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int lire_entier_securise(int *resultat, int min, int max) {
    char buffer[100];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return 0;
    }
    
    char *endptr;
    long val = strtol(buffer, &endptr, 10);
    
    if (endptr == buffer || *endptr != '\n') {
        return 0;
    }
    
    if (val < min || val > max) {
        return 0;
    }
    
    *resultat = (int)val;
    return 1;
}
