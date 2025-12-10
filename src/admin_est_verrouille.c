/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int admin_est_verrouille(Admin *admin) {
    if (admin->tentatives_echec >= MAX_TENTATIVES) {
        time_t now = time(NULL);
        double secondes = difftime(now, admin->derniere_tentative);
        
        if (secondes < 300) {
            int minutes_restantes = (300 - (int)secondes) / 60 + 1;
            printf("\n🔒 Compte verrouillé! Réessayez dans %d minute(s).\n", minutes_restantes);
            return 1;
        } else {
            admin->tentatives_echec = 0;
        }
    }
    return 0;
}
