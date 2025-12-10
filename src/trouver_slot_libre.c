/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int trouver_slot_libre() {
    for (int id = 1; id < prochain_id; id++) {
        int trouve = 0;
        for (int i = 0; i < nombre_joueurs; i++) {
            if (joueurs[i].id == id) {
                trouve = 1;
                break;
            }
        }
        if (!trouve) {
            return id;
        }
    }
    return prochain_id++;
}
