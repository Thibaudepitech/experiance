/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int lire_chaine_securise(char *buffer, int taille) {
    if (fgets(buffer, taille, stdin) == NULL) {
        return 0;
    }
    
    buffer[strcspn(buffer, "\n")] = 0;
    
    for (int i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] < 32 && buffer[i] != '\t') {
            return 0;
        }
    }
    
    return 1;
}
