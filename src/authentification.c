/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int authentification() {
    effacer_ecran();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                  🔐 AUTHENTIFICATION                       ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    if (nombre_admins == 0) {
        printf("❌ Aucun admin enregistré!\n");
        return -1;
    }
    
    printf("Liste des admins:\n");
    for (int i = 0; i < nombre_admins; i++) {
        if (admins[i].actif) {
            if (admins[i].est_maitre) {
                printf("  ⭐ %s (Discord: %s) [MAÎTRE]\n", admins[i].pseudo, admins[i].discord);
            } else {
                printf("  • %s (Discord: %s)\n", admins[i].pseudo, admins[i].discord);
            }
        }
    }
    
    char pseudo[TAILLE_NOM];
    printf("\nVotre pseudo: ");
    if (!lire_chaine_securise(pseudo, sizeof(pseudo))) {
        printf("\n❌ Entrée invalide!\n");
        pause_ecran();
        return -1;
    }
    
    int idx = trouver_admin_par_pseudo(pseudo);
    if (idx == -1) {
        printf("\n❌ Admin introuvable!\n");
        pause_ecran();
        return -1;
    }
    
    if (admin_est_verrouille(&admins[idx])) {
        pause_ecran();
        return -1;
    }
    
    char password[TAILLE_PASSWORD];
    printf("Mot de passe: ");
    masquer_input_password(password, sizeof(password));
    
    char hash[TAILLE_HASH];
    hash_password(password, hash);
    memset(password, 0, sizeof(password));
    
    if (strcmp(hash, admins[idx].password_hash) == 0) {
        admins[idx].tentatives_echec = 0;
        sauvegarder_admins();
        
        printf("\n✅ Connexion réussie!\n");
        printf("   Bienvenue %s (Discord: %s)\n", admins[idx].pseudo, admins[idx].discord);
        if (admins[idx].est_maitre) {
            printf("   ⭐ Statut: Admin MAÎTRE\n");
        }
        pause_ecran();
        return idx;
    } else {
        admins[idx].tentatives_echec++;
        admins[idx].derniere_tentative = time(NULL);
        sauvegarder_admins();
        
        int restantes = MAX_TENTATIVES - admins[idx].tentatives_echec;
        if (restantes > 0) {
            printf("\n❌ Mot de passe incorrect! (%d tentative(s) restante(s))\n", restantes);
        } else {
            printf("\n🔒 Compte verrouillé pour 5 minutes!\n");
        }
        pause_ecran();
        return -1;
    }
}
