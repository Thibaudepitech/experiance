/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

void ajouter_historique(const char *action, int joueur_id, const char *joueur_nom, 
                       long long ancien_montant, long long nouveau_montant) {
    if (admin_connecte_id < 0 || admin_connecte_id >= nombre_admins) return;
    if (action == NULL || joueur_nom == NULL) return;
    
    if (nombre_historique >= MAX_HISTORIQUE) {
        for (int i = 0; i < nombre_historique - 1; i++) {
            historique[i] = historique[i + 1];
        }
        nombre_historique--;
    }
    
    historique[nombre_historique].timestamp = time(NULL);
    historique[nombre_historique].admin_id = admins[admin_connecte_id].id;
    strncpy(historique[nombre_historique].admin_pseudo, admins[admin_connecte_id].pseudo, TAILLE_NOM - 1);
    historique[nombre_historique].admin_pseudo[TAILLE_NOM - 1] = '\0';
    strncpy(historique[nombre_historique].admin_discord, admins[admin_connecte_id].discord, TAILLE_DISCORD - 1);
    historique[nombre_historique].admin_discord[TAILLE_DISCORD - 1] = '\0';
    strncpy(historique[nombre_historique].action, action, 199);
    historique[nombre_historique].action[199] = '\0';
    historique[nombre_historique].joueur_id = joueur_id;
    strncpy(historique[nombre_historique].joueur_nom, joueur_nom, TAILLE_NOM - 1);
    historique[nombre_historique].joueur_nom[TAILLE_NOM - 1] = '\0';
    historique[nombre_historique].ancien_montant = ancien_montant;
    historique[nombre_historique].nouveau_montant = nouveau_montant;
    
    nombre_historique++;
    sauvegarder_historique();
}
