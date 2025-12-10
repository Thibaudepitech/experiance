/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

void afficher_joueurs(void) {
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                BASE DE DONNÉES - JOUEURS                   ║\n");
    printf("╠════════════╦═══════════════════════════╦═══════════════════╣\n");
    printf("║ ID         ║ Nom                       ║ Argent            ║\n");
    printf("╠════════════╬═══════════════════════════╬═══════════════════╣\n");
    
    if (nombre_joueurs == 0) {
        printf("╠════════════╩═══════════════════════════╩═══════════════════╣\n");
        printf("║    Aucun joueur enregistré                                 ║\n");
        printf("╚════════════════════════════════════════════════════════════╝\n");
        return;
    }
    
    int actifs = 0;
    long long total_argent = 0;
    for (int i = 0; i < nombre_joueurs; i++) {
        if (joueurs[i].actif) {
            printf("║ %-2d         ║ %-25s ║   %14lld€ ║\n", 
                   joueurs[i].id, joueurs[i].nom, joueurs[i].argent);
            actifs++;
            total_argent += joueurs[i].argent;
        }
    }
    
    printf("╠════════════╩═══════════════════════════╩═══════════════════╣\n");
    printf("║ Total: %4d joueur(s)               Total: %14lld€ ║\n", actifs, total_argent);
    printf("╚════════════════════════════════════════════════════════════╝\n");
}
