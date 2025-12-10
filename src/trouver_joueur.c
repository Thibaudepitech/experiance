/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int trouver_joueur(const char *nom) {
    if (nom == NULL || strlen(nom) == 0) return -1;
    
    for (int i = 0; i < nombre_joueurs; i++) {
        if (joueurs[i].actif && strcasecmp(joueurs[i].nom, nom) == 0) {
            return i;
        }
    }
    return -1;
}
