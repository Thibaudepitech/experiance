/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int trouver_correspondances(const char *prefixe, int resultats[], int max_resultats) {
    if (prefixe == NULL || strlen(prefixe) == 0) return 0;
    
    int count = 0;
    int len = strlen(prefixe);
    
    for (int i = 0; i < nombre_joueurs && count < max_resultats; i++) {
        if (joueurs[i].actif && strncasecmp(joueurs[i].nom, prefixe, len) == 0) {
            resultats[count] = i;
            count++;
        }
    }
    
    return count;
}
