/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

void afficher_menu() {
    effacer_ecran();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║             💰 GESTIONNAIRE DE JOUEURS 💰                  ║\n");
    printf("║                                                            ║\n");
    printf("║  👤 Connecté: %-30s               ║\n", admins[admin_connecte_id].pseudo);
    printf("║  💬 Discord: %-31s               ║\n", admins[admin_connecte_id].discord);
    if (admins[admin_connecte_id].est_maitre) {
        printf("║  ⭐ Statut: ADMIN MAÎTRE                                   ║\n");
    }
    printf("╚════════════════════════════════════════════════════════════╝\n");
    
    afficher_joueurs();
    
    printf("\n┌────────────────────────────────────────────────────────────┐\n");
    printf("│  1️⃣  Ajouter un joueur                                      │\n");
    printf("│  2️⃣  Add/Supp de l'argent (plusieurs joueurs)               │\n");
    printf("│  3️⃣  Modifier l'argent d'un seul joueur                     │\n");
    printf("│  4️⃣  Modifier la note d'un joueur                           │\n");
    printf("│  5️⃣  Supprimer un joueur                                    │\n");
    printf("│  6️⃣  Statistiques                                           │\n");
    printf("│  7️⃣  📜 Voir l'historique                                   │\n");
    
    if (admins[admin_connecte_id].est_maitre) {
        printf("│  8️⃣  ⭐ Gérer les admins                                    │\n");
    } else {
        printf("│  8️⃣  👥 Changer mon mot de passe                            │\n");
    }
    
    printf("│  0️⃣  Quitter                                                │\n");
    printf("└────────────────────────────────────────────────────────────┘\n");
    printf("\n➤ Votre choix: ");
}
