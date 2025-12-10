/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int trouver_joueur_par_id(int id) {
    if (id < 1) return -1;
    
    for (int i = 0; i < nombre_joueurs; i++) {
        if (joueurs[i].actif && joueurs[i].id == id) {
            return i;
        }
    }
    return -1;
}
