/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "include/my.h"

int main() {
    if (charger_db() < 0) {
        printf("⚠️  Erreur lors du chargement de la base joueurs!\n");
    }
    if (charger_admins() < 0) {
        printf("⚠️  Erreur lors du chargement des admins!\n");
    }
    if (charger_historique() < 0) {
        printf("⚠️  Erreur lors du chargement de l'historique!\n");
    }
    
    initialiser_premier_admin();
    
    if (nombre_admins > 0) {
        int tentatives = 0;
        while (tentatives < 3) {
            admin_connecte_id = authentification();
            if (admin_connecte_id != -1) break;
            tentatives++;
        }
        
        if (admin_connecte_id == -1) {
            printf("\n❌ Trop de tentatives échouées!\n");
            return 1;
        }
    }
    
    int choix;
    while (1) {
        afficher_menu();
        
        if (!lire_entier_securise(&choix, 0, 8)) {
            printf("\n❌ Choix invalide!\n");
            pause_ecran();
            continue;
        }
        
        switch (choix) {
            case 1:
                ajouter_rapide();
                break;
                
            case 2:
                modifier_multiple_rapide();
                break;
                
            case 3: {
                effacer_ecran();
                afficher_joueurs();
                printf("\n✏️  MODIFICATION D'UN JOUEUR\n");
                printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
                
                char buffer[TAILLE_NOM];
                printf("Nom ou ID du joueur: ");
                if (!lire_chaine_securise(buffer, sizeof(buffer))) break;
                
                int idx = -1;
                if (isdigit(buffer[0])) {
                    idx = trouver_joueur_par_id(atoi(buffer));
                } else {
                    idx = trouver_joueur(buffer);
                }
                
                if (idx == -1) {
                    printf("\n❌ Joueur introuvable!\n");
                    pause_ecran();
                    break;
                }
                
                long long ancien = joueurs[idx].argent;
                printf("\nJoueur: #%d %s (actuellement: %lld€)\n", 
                       joueurs[idx].id, joueurs[idx].nom, ancien);
                
                long long montant;
                printf("Nouveau montant: ");
                if (lire_long_long_securise(&montant)) {
                    joueurs[idx].argent = montant;
                    
                    char action[200];
                    snprintf(action, sizeof(action), "Modification directe du montant");
                    ajouter_historique(action, joueurs[idx].id, joueurs[idx].nom, 
                                      ancien, montant);
                    
                    sauvegarder_db();
                    printf("\n✅ Argent modifié: %lld€\n", montant);
                } else {
                    printf("\n❌ Montant invalide!\n");
                }
                pause_ecran();
                break;
            }
                
            case 4: {
                effacer_ecran();
                afficher_joueurs();
                printf("\n📝 MODIFICATION DE NOTE\n");
                printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
                
                char buffer[TAILLE_NOM];
                printf("Nom ou ID du joueur: ");
                if (!lire_chaine_securise(buffer, sizeof(buffer))) break;
                
                int idx = -1;
                if (isdigit(buffer[0])) {
                    idx = trouver_joueur_par_id(atoi(buffer));
                } else {
                    idx = trouver_joueur(buffer);
                }
                
                if (idx == -1) {
                    printf("\n❌ Joueur introuvable!\n");
                    pause_ecran();
                    break;
                }
                
                printf("\nJoueur: #%d %s (%lld€)\n", 
                       joueurs[idx].id, joueurs[idx].nom, joueurs[idx].argent);
                
                if (strlen(joueurs[idx].note) > 0) {
                    printf("Note actuelle: %s\n\n", joueurs[idx].note);
                } else {
                    printf("Aucune note actuellement.\n\n");
                }
                
                printf("Nouvelle note (Entrée = effacer): ");
                char note[TAILLE_NOTE];
                if (!lire_chaine_securise(note, sizeof(note))) break;
                
                strncpy(joueurs[idx].note, note, TAILLE_NOTE - 1);
                joueurs[idx].note[TAILLE_NOTE - 1] = '\0';
                
                char action[200];
                if (strlen(note) > 0) {
                    snprintf(action, sizeof(action), "Modification de la note");
                } else {
                    snprintf(action, sizeof(action), "Suppression de la note");
                }
                ajouter_historique(action, joueurs[idx].id, joueurs[idx].nom, 
                                  joueurs[idx].argent, joueurs[idx].argent);
                
                sauvegarder_db();
                
                if (strlen(note) > 0) {
                    printf("\n✅ Note mise à jour!\n");
                } else {
                    printf("\n✅ Note effacée!\n");
                }
                
                pause_ecran();
                break;
            }
                
            case 5: {
                effacer_ecran();
                afficher_joueurs();
                printf("\n🗑️  SUPPRESSION D'UN JOUEUR\n");
                printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
                
                char buffer[TAILLE_NOM];
                printf("Nom ou ID du joueur: ");
                if (!lire_chaine_securise(buffer, sizeof(buffer))) break;
                
                int idx = -1;
                if (isdigit(buffer[0])) {
                    idx = trouver_joueur_par_id(atoi(buffer));
                } else {
                    idx = trouver_joueur(buffer);
                }
                
                if (idx == -1) {
                    printf("\n❌ Joueur introuvable!\n");
                    pause_ecran();
                    break;
                }
                
                printf("\n⚠️  Supprimer: #%d %s (%lld€)\n", 
                       joueurs[idx].id, joueurs[idx].nom, joueurs[idx].argent);
                printf("Confirmer (o/n): ");
                
                char confirm[10];
                if (lire_chaine_securise(confirm, sizeof(confirm))) {
                    if (confirm[0] == 'o' || confirm[0] == 'O') {
                        char action[200];
                        snprintf(action, sizeof(action), "Suppression du joueur");
                        ajouter_historique(action, joueurs[idx].id, joueurs[idx].nom, 
                                          joueurs[idx].argent, 0);
                        
                        joueurs[idx].actif = 0;
                        sauvegarder_db();
                        printf("\n✅ Joueur supprimé!\n");
                    } else {
                        printf("\n❌ Suppression annulée.\n");
                    }
                }
                pause_ecran();
                break;
            }
                
            case 6: {
                effacer_ecran();
                
                if (nombre_joueurs == 0) {
                    printf("\n❌ Aucune statistique disponible.\n");
                    pause_ecran();
                    break;
                }
                
                int actifs = 0;
                long long total = 0, max = LLONG_MIN, min = LLONG_MAX;
                int idx_riche = -1, idx_pauvre = -1;
                
                for (int i = 0; i < nombre_joueurs; i++) {
                    if (joueurs[i].actif) {
                        actifs++;
                        total += joueurs[i].argent;
                        if (joueurs[i].argent > max) {
                            max = joueurs[i].argent;
                            idx_riche = i;
                        }
                        if (joueurs[i].argent < min) {
                            min = joueurs[i].argent;
                            idx_pauvre = i;
                        }
                    }
                }
                
                if (actifs == 0) {
                    printf("\n❌ Aucun joueur actif.\n");
                    pause_ecran();
                    break;
                }
                
                printf("\n╔═══════════════════════════════════════════════════════╗\n");
                printf("║                   STATISTIQUES                        ║\n");
                printf("╚═══════════════════════════════════════════════════════╝\n\n");
                printf("  👥 Nombre de joueurs: %d\n", actifs);
                printf("  💰 Argent total:      %lld€\n", total);
                printf("  📊 Moyenne:           %lld€\n", total / actifs);
                printf("  🏆 Plus riche:        #%d %s (%lld€)\n", 
                       joueurs[idx_riche].id, joueurs[idx_riche].nom, max);
                printf("  📉 Plus pauvre:       #%d %s (%lld€)\n\n", 
                       joueurs[idx_pauvre].id, joueurs[idx_pauvre].nom, min);
                
                pause_ecran();
                break;
            }
                
            case 7:
                afficher_historique();
                break;
                
            case 8:
                if (admins[admin_connecte_id].est_maitre) {
                    gerer_admins();
                } else {
                    effacer_ecran();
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
                        break;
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
                break;
                
            case 0:
                effacer_ecran();
                printf("\n✅ Données sauvegardées. Au revoir! 👋\n\n");
                return 0;
                
            default:
                printf("\n❌ Choix invalide!\n");
                pause_ecran();
        }
    }

    return 0;
}
