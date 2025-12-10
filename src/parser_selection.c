/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int parser_selection(const char *input, int indices[], int max_indices) {
    if (input == NULL || strlen(input) == 0) return 0;
    
    char buffer[512];
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    int count = 0;
    
    if (strcasecmp(buffer, "tous") == 0 || strcasecmp(buffer, "all") == 0) {
        for (int i = 0; i < nombre_joueurs && count < max_indices; i++) {
            if (joueurs[i].actif) {
                indices[count++] = i;
            }
        }
        return count;
    }
    
    char *token = strtok(buffer, ",");
    while (token != NULL && count < max_indices) {
        while (*token == ' ') token++;
        char *end = token + strlen(token) - 1;
        while (end > token && *end == ' ') *end-- = '\0';
        
        if (isdigit(token[0])) {
            int id = atoi(token);
            int idx = trouver_joueur_par_id(id);
            if (idx != -1) {
                indices[count++] = idx;
            } else {
                printf("  ⚠️  ID #%d introuvable\n", id);
            }
        }
        else if (strchr(token, '*') != NULL) {
            char *star = strchr(token, '*');
            *star = '\0';
            
            int correspondances[MAX_JOUEURS];
            int nb_corr = trouver_correspondances(token, correspondances, MAX_JOUEURS);
            
            if (nb_corr == 0) {
                printf("  ❌ Aucun joueur ne commence par '%s'\n", token);
            } else if (nb_corr == 1) {
                indices[count++] = correspondances[0];
                printf("  ✓ '%s*' → %s\n", token, joueurs[correspondances[0]].nom);
            } else {
                printf("  ⚠️  '%s*' correspond à plusieurs joueurs:\n", token);
                for (int i = 0; i < nb_corr; i++) {
                    printf("     #%d %s\n", joueurs[correspondances[i]].id, 
                           joueurs[correspondances[i]].nom);
                }
                printf("  💡 Utilisez l'ID ou tapez plus de lettres\n");
            }
        }
        else {
            int idx = trouver_joueur(token);
            if (idx != -1) {
                indices[count++] = idx;
            } else {
                printf("  ❌ '%s' introuvable\n", token);
            }
        }
        
        token = strtok(NULL, ",");
    }
    
    return count;
}
