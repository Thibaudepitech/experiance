/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

void initialiser_premier_admin() {
    if (nombre_admins == 0) {
        effacer_ecran();
        printf("\n╔════════════════════════════════════════════════════════════╗\n");
        printf("║         🔐 CONFIGURATION INITIALE - PREMIER ADMIN          ║\n");
        printf("╚════════════════════════════════════════════════════════════╝\n\n");
        printf("⚠️  Première utilisation détectée!\n");
        printf("    Créons le compte MAÎTRE (accès complet).\n\n");
        
        char pseudo[TAILLE_NOM], discord[TAILLE_DISCORD], password[TAILLE_PASSWORD];
        
        printf("Votre pseudo: ");
        if (!lire_chaine_securise(pseudo, sizeof(pseudo)) || strlen(pseudo) == 0) {
            printf("❌ Pseudo invalide!\n");
            exit(1);
        }
        
        printf("Votre pseudo Discord (ex: username#1234): ");
        if (!lire_chaine_securise(discord, sizeof(discord)) || strlen(discord) == 0) {
            printf("❌ Discord invalide!\n");
            exit(1);
        }
        
        printf("\n🔒 Création du mot de passe\n\n");
        
        int password_ok = 0;
        while (!password_ok) {
            printf("Mot de passe: ");
            masquer_input_password(password, sizeof(password));
            
            if (verifier_force_password(password)) {
                char password2[TAILLE_PASSWORD];
                printf("Confirmer le mot de passe: ");
                masquer_input_password(password2, sizeof(password2));
                
                if (strcmp(password, password2) == 0) {
                    password_ok = 1;
                    memset(password2, 0, sizeof(password2));
                } else {
                    printf("\n❌ Les mots de passe ne correspondent pas!\n\n");
                }
            }
        }
        
        if (ajouter_admin(pseudo, discord, password, 1) != -1) {
            admin_connecte_id = 0;
            printf("\n✅ Admin MAÎTRE créé avec succès!\n");
            printf("   ⭐ Vous avez tous les privilèges!\n");
            printf("   Pseudo: %s\n", pseudo);
            printf("   Discord: %s\n", discord);
        } else {
            printf("\n❌ Erreur lors de la création!\n");
            exit(1);
        }
        
        memset(password, 0, sizeof(password));
        pause_ecran();
    }
}
