/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int ajouter_admin(const char *pseudo, const char *discord, const char *password, int est_maitre) {
    if (pseudo == NULL || discord == NULL || password == NULL) return -1;
    if (strlen(pseudo) == 0 || strlen(discord) == 0 || strlen(password) == 0) return -1;
    
    if (nombre_admins >= MAX_ADMINS) {
        printf("\n❌ Trop d'admins!\n");
        return -1;
    }
    
    if (trouver_admin_par_pseudo(pseudo) != -1) {
        printf("\n❌ Cet admin existe déjà!\n");
        return -1;
    }
    
    if (!verifier_force_password(password)) {
        return -1;
    }
    
    admins[nombre_admins].id = nombre_admins + 1;
    strncpy(admins[nombre_admins].pseudo, pseudo, TAILLE_NOM - 1);
    admins[nombre_admins].pseudo[TAILLE_NOM - 1] = '\0';
    strncpy(admins[nombre_admins].discord, discord, TAILLE_DISCORD - 1);
    admins[nombre_admins].discord[TAILLE_DISCORD - 1] = '\0';
    hash_password(password, admins[nombre_admins].password_hash);
    admins[nombre_admins].actif = 1;
    admins[nombre_admins].tentatives_echec = 0;
    admins[nombre_admins].derniere_tentative = 0;
    admins[nombre_admins].est_maitre = est_maitre;
    nombre_admins++;
    
    sauvegarder_admins();
    return nombre_admins - 1;
}
