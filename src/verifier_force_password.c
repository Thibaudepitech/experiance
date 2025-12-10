/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int verifier_force_password(const char *password) {
    if (strlen(password) == 0) {
        printf("\n❌ Le mot de passe ne peut pas être vide!\n");
        return 0;
    }
    return 1;
}
