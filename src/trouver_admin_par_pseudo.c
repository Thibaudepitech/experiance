/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int trouver_admin_par_pseudo(const char *pseudo) {
    if (pseudo == NULL || strlen(pseudo) == 0) return -1;
    
    for (int i = 0; i < nombre_admins; i++) {
        if (admins[i].actif && strcasecmp(admins[i].pseudo, pseudo) == 0) {
            return i;
        }
    }
    return -1;
}
