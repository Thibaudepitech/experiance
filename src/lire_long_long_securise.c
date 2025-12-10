/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int lire_long_long_securise(long long *resultat) {
    char buffer[100];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return 0;
    }
    
    char *ptr = buffer;
    while (*ptr == ' ' || *ptr == '\t') ptr++;
    
    if (*ptr == '\n' || *ptr == '\0') {
        *resultat = 0;
        return 1;
    }
    
    char *endptr;
    long long val = strtoll(ptr, &endptr, 10);
    
    if (endptr == ptr) {
        return 0;
    }

    while (*endptr == ' ' || *endptr == '\t') endptr++;
    if (*endptr != '\n' && *endptr != '\0') {
        return 0;
    }
    
    *resultat = val;
    return 1;
}
