/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

void afficher_historique(void) {
    effacer_ecran();
    printf("\n╔════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                            📜 HISTORIQUE DES ACTIONS                           ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════════╝\n\n");
    
    if (nombre_historique == 0) {
        printf("❌ Aucun historique disponible.\n");
        pause_ecran();
        return;
    }
    
    printf("Affichage: (1) Tout (2) Par joueur (3) Par admin: ");
    int choix;
    if (!lire_entier_securise(&choix, 1, 3)) {
        printf("❌ Choix invalide!\n");
        pause_ecran();
        return;
    }
    
    char filtre[TAILLE_NOM] = "";
    if (choix == 2) {
        printf("Nom du joueur: ");
        if (!lire_chaine_securise(filtre, sizeof(filtre))) return;
    } else if (choix == 3) {
        printf("Pseudo de l'admin: ");
        if (!lire_chaine_securise(filtre, sizeof(filtre))) return;
    }
    
    effacer_ecran();
    printf("\n📜 HISTORIQUE\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
    
    int affiche = 0;
    for (int i = nombre_historique - 1; i >= 0; i--) {
        if (choix == 2 && strcasecmp(historique[i].joueur_nom, filtre) != 0) continue;
        if (choix == 3 && strcasecmp(historique[i].admin_pseudo, filtre) != 0) continue;
        
        char time_str[100];
        struct tm *tm_info = localtime(&historique[i].timestamp);
        if (tm_info == NULL) continue;
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);
        
        printf("🕐 %s\n", time_str);
        printf("👤 Admin: %s (Discord: %s)\n", 
               historique[i].admin_pseudo, historique[i].admin_discord);
        printf("⚡ Action: %s\n", historique[i].action);
        printf("🎮 Joueur: #%d %s\n", historique[i].joueur_id, historique[i].joueur_nom);
        
        if (historique[i].ancien_montant != historique[i].nouveau_montant) {
            long long diff = historique[i].nouveau_montant - historique[i].ancien_montant;
            printf("💰 Montant: %lld€ → %lld€ (%+lld€)\n", 
                   historique[i].ancien_montant, historique[i].nouveau_montant, diff);
        }
        
        printf("────────────────────────────────────────────────────────────────────────────────\n");
        affiche++;
    }
    
    printf("\n📊 %d action(s) affichée(s)\n", affiche);
    pause_ecran();
}
