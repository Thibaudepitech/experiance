/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

void modifier_multiple_rapide() {
    effacer_ecran();
    afficher_joueurs();
    
    printf("\n💰 MODIFICATION RAPIDE D'ARGENT\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
    printf("💡 Utilisez:\n");
    printf("   • IDs (ex: 1,2,3)\n");
    printf("   • Noms avec * (ex: Ali*,Bob*)\n");
    printf("   • 'tous' pour tous les joueurs\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
    
    char buffer[512];
    printf("Sélection: ");
    if (!lire_chaine_securise(buffer, sizeof(buffer))) return;
    
    int indices[MAX_JOUEURS];
    int count = parser_selection(buffer, indices, MAX_JOUEURS);
    
    if (count == 0) {
        printf("\n❌ Aucun joueur sélectionné!\n");
        pause_ecran();
        return;
    }
    
    printf("\n📋 %d joueur(s) sélectionné(s):\n", count);
    for (int i = 0; i < count; i++) {
        printf("   #%d %s (%lld€)\n", joueurs[indices[i]].id, 
               joueurs[indices[i]].nom, joueurs[indices[i]].argent);
    }
    
    long long montant;
    printf("\nMontant à ajouter/retirer: ");
    if (!lire_long_long_securise(&montant)) {
        printf("❌ Montant invalide!\n");
        pause_ecran();
        return;
    }
    
    printf("\n✨ Application...\n");
    for (int i = 0; i < count; i++) {
        long long ancien = joueurs[indices[i]].argent;
        joueurs[indices[i]].argent += montant;
        
        char action[200];
        if (montant >= 0) {
            snprintf(action, sizeof(action), "Ajout de %lld€", montant);
        } else {
            snprintf(action, sizeof(action), "Retrait de %lld€", -montant);
        }
        ajouter_historique(action, joueurs[indices[i]].id, joueurs[indices[i]].nom, 
                          ancien, joueurs[indices[i]].argent);
        
        printf("   ✓ #%d %-20s %+lld€ → %lld€\n", 
               joueurs[indices[i]].id, joueurs[indices[i]].nom, 
               montant, joueurs[indices[i]].argent);
    }
    
    sauvegarder_db();
    printf("\n✅ %d joueur(s) modifié(s)!\n", count);
    pause_ecran();
}
