/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

void ajouter_rapide() {
    effacer_ecran();
    printf("\n➕ AJOUT RAPIDE DE JOUEUR\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
    
    char nom[TAILLE_NOM];
    printf("Nom du joueur: ");
    if (!lire_chaine_securise(nom, sizeof(nom)) || strlen(nom) == 0) {
        printf("❌ Nom invalide!\n");
        pause_ecran();
        return;
    }
    
    long long argent;
    printf("Argent initial (Entrée = 0€): ");
    if (!lire_long_long_securise(&argent)) {
        printf("❌ Montant invalide!\n");
        pause_ecran();
        return;
    }
    
    ajouter_joueur(nom, argent);
    pause_ecran();
}
