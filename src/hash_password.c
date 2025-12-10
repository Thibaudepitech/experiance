/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

void hash_password(const char *password, char *hash_output) {
    unsigned long hash = 5381;
    int c;
    const char *str = password;
    
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    
    str = password;
    unsigned long hash2 = 0;
    while ((c = *str++)) {
        hash2 = hash2 * 33 + c;
    }
    
    snprintf(hash_output, TAILLE_HASH, "%016lx%016lx", hash, hash2);
}
