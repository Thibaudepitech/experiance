/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

void gerer_admins() {
    if (!admins[admin_connecte_id].est_maitre) {
        effacer_ecran();
        printf("\n╔════════════════════════════════════════════════════════════╗\n");
        printf("║                  ⛔ ACCÈS REFUSÉ                           ║\n");
        printf("╚════════════════════════════════════════════════════════════╝\n\n");
        printf("❌ Seul l'admin MAÎTRE peut gérer les autres admins!\n");
        pause_ecran();
        return;
    }
    
    while (1) {
        effacer_ecran();
        printf("\n╔════════════════════════════════════════════════════════════╗\n");
        printf("║                  👥 GESTION DES ADMINS                     ║\n");
        printf("╚════════════════════════════════════════════════════════════╝\n\n");
        
        printf("Liste des admins:\n");
        for (int i = 0; i < nombre_admins; i++) {
            if (admins[i].actif) {
                if (admins[i].est_maitre) {
                    printf("  #%d ⭐ %s (Discord: %s) [MAÎTRE]\n", 
                           admins[i].id, admins[i].pseudo, admins[i].discord);
                } else {
                    printf("  #%d %s (Discord: %s)\n", 
                           admins[i].id, admins[i].pseudo, admins[i].discord);
                }
            }
        }
        
        printf("\n1️⃣  Ajouter un admin\n");
        printf("2️⃣  Supprimer un admin\n");
        printf("3️⃣  Changer mon mot de passe\n");
        printf("4️⃣  Changer le mot de passe d'un autre admin\n");
        printf("0️⃣  Retour\n\n");
        printf("➤ Choix: ");
        
        int choix;
        if (!lire_entier_securise(&choix, 0, 4)) {
            printf("❌ Choix invalide!\n");
            pause_ecran();
            continue;
        }
        
        if (choix == 0) break;
        
        if (choix == 1) {
            char pseudo[TAILLE_NOM], discord[TAILLE_DISCORD], password[TAILLE_PASSWORD];
            printf("\nPseudo du nouvel admin: ");
            if (!lire_chaine_securise(pseudo, sizeof(pseudo)) || strlen(pseudo) == 0) {
                printf("❌ Pseudo invalide!\n");
                pause_ecran();
                continue;
            }
            
            printf("Pseudo Discord: ");
            if (!lire_chaine_securise(discord, sizeof(discord)) || strlen(discord) == 0) {
                printf("❌ Discord invalide!\n");
                pause_ecran();
                continue;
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
            
            if (ajouter_admin(pseudo, discord, password, 0) != -1) {
                printf("\n✅ Admin ajouté!\n");
            }
            memset(password, 0, sizeof(password));
            pause_ecran();
        }
        else if (choix == 2) {
            char pseudo[TAILLE_NOM];
            printf("\nPseudo de l'admin à supprimer: ");
            if (!lire_chaine_securise(pseudo, sizeof(pseudo))) continue;
            
            int idx = trouver_admin_par_pseudo(pseudo);
            if (idx != -1) {
                if (nombre_admins == 1) {
                    printf("\n❌ Impossible de supprimer le dernier admin!\n");
                } else if (idx == admin_connecte_id) {
                    printf("\n❌ Impossible de supprimer votre propre compte!\n");
                } else {
                    admins[idx].actif = 0;
                    sauvegarder_admins();
                    printf("\n✅ Admin supprimé!\n");
                }
            } else {
                printf("\n❌ Admin introuvable!\n");
            }
            pause_ecran();
        }
        else if (choix == 3) {
            printf("\n🔒 Changement de mot de passe pour: %s\n\n", admins[admin_connecte_id].pseudo);
            
            char ancien_pwd[TAILLE_PASSWORD], nouveau_pwd[TAILLE_PASSWORD];
            printf("Ancien mot de passe: ");
            masquer_input_password(ancien_pwd, sizeof(ancien_pwd));
            
            char hash[TAILLE_HASH];
            hash_password(ancien_pwd, hash);
            memset(ancien_pwd, 0, sizeof(ancien_pwd));
            
            if (strcmp(hash, admins[admin_connecte_id].password_hash) != 0) {
                printf("\n❌ Ancien mot de passe incorrect!\n");
                pause_ecran();
                continue;
            }
            
            printf("\n🔒 Nouveau mot de passe\n\n");
            
            int password_ok = 0;
            while (!password_ok) {
                printf("Nouveau mot de passe: ");
                masquer_input_password(nouveau_pwd, sizeof(nouveau_pwd));
                
                if (verifier_force_password(nouveau_pwd)) {
                    char password2[TAILLE_PASSWORD];
                    printf("Confirmer le nouveau mot de passe: ");
                    masquer_input_password(password2, sizeof(password2));
                    
                    if (strcmp(nouveau_pwd, password2) == 0) {
                        password_ok = 1;
                        memset(password2, 0, sizeof(password2));
                    } else {
                        printf("\n❌ Les mots de passe ne correspondent pas!\n\n");
                    }
                }
            }
            
            hash_password(nouveau_pwd, admins[admin_connecte_id].password_hash);
            memset(nouveau_pwd, 0, sizeof(nouveau_pwd));
            sauvegarder_admins();
            
            printf("\n✅ Mot de passe changé avec succès!\n");
            pause_ecran();
        }
        else if (choix == 4) {
            char pseudo[TAILLE_NOM];
            printf("\nPseudo de l'admin dont vous voulez changer le mot de passe: ");
            if (!lire_chaine_securise(pseudo, sizeof(pseudo))) continue;
            
            int idx = trouver_admin_par_pseudo(pseudo);
            if (idx == -1) {
                printf("\n❌ Admin introuvable!\n");
                pause_ecran();
                continue;
            }
            
            if (idx == admin_connecte_id) {
                printf("\n❌ Utilisez l'option 3 pour changer votre propre mot de passe!\n");
                pause_ecran();
                continue;
            }
            
            printf("\n🔒 Changement de mot de passe pour: %s (Discord: %s)\n\n", 
                   admins[idx].pseudo, admins[idx].discord);
            
            char nouveau_pwd[TAILLE_PASSWORD];
            int password_ok = 0;
            while (!password_ok) {
                printf("Nouveau mot de passe: ");
                masquer_input_password(nouveau_pwd, sizeof(nouveau_pwd));
                
                if (verifier_force_password(nouveau_pwd)) {
                    char password2[TAILLE_PASSWORD];
                    printf("Confirmer le nouveau mot de passe: ");
                    masquer_input_password(password2, sizeof(password2));
                    
                    if (strcmp(nouveau_pwd, password2) == 0) {
                        password_ok = 1;
                        memset(password2, 0, sizeof(password2));
                    } else {
                        printf("\n❌ Les mots de passe ne correspondent pas!\n\n");
                    }
                }
            }
            
            hash_password(nouveau_pwd, admins[idx].password_hash);
            memset(nouveau_pwd, 0, sizeof(nouveau_pwd));
            
            admins[idx].tentatives_echec = 0;
            admins[idx].derniere_tentative = 0;
            
            sauvegarder_admins();
            
            printf("\n✅ Mot de passe changé avec succès pour %s!\n", admins[idx].pseudo);
            printf("   Les tentatives échouées ont été réinitialisées.\n");
            pause_ecran();
        }
    }
}
