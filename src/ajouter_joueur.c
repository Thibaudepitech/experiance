/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int ajouter_joueur(const char *nom, long long argent) {
    if (nom == NULL || strlen(nom) == 0) {
        printf("\n❌ Nom invalide!\n");
        return -1;
    }
    
    if (nombre_joueurs >= MAX_JOUEURS) {
        printf("\n❌ Base de données pleine! Maximum %d joueurs.\n", MAX_JOUEURS);
        return -1;
    }
    
    if (trouver_joueur(nom) != -1) {
        printf("\n❌ Le joueur '%s' existe déjà!\n", nom);
        return -1;
    }
    
    int nouvel_id = trouver_slot_libre();
    
    joueurs[nombre_joueurs].id = nouvel_id;
    strncpy(joueurs[nombre_joueurs].nom, nom, TAILLE_NOM - 1);
    joueurs[nombre_joueurs].nom[TAILLE_NOM - 1] = '\0';
    joueurs[nombre_joueurs].argent = argent;
    joueurs[nombre_joueurs].actif = 1;
    joueurs[nombre_joueurs].note[0] = '\0';
    nombre_joueurs++;
    
    char action[200];
    snprintf(action, sizeof(action), "Ajout du joueur avec %lld€", argent);
    ajouter_historique(action, nouvel_id, nom, 0, argent);
    
    printf("\n✅ Joueur #%d '%s' ajouté avec %lld€\n", nouvel_id, nom, argent);
    sauvegarder_db();
    return 0;
}
