/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int charger_db() {
    int fd = open(FICHIER_DB, O_RDONLY);
    if (fd == -1) return 0;
    
    if (read(fd, &nombre_joueurs, sizeof(int)) != sizeof(int) ||
        nombre_joueurs < 0 || nombre_joueurs > MAX_JOUEURS) {
        close(fd);
        return -1;
    }
    
    if (read(fd, &prochain_id, sizeof(int)) != sizeof(int) ||
        prochain_id < 1) {
        close(fd);
        return -1;
    }
    
    if (read(fd, joueurs, sizeof(Joueur) * nombre_joueurs) != sizeof(Joueur) * nombre_joueurs) {
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}
