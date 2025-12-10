/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int sauvegarder_db() {
    int fd = open(FICHIER_DB, O_CREAT | O_WRONLY | O_TRUNC, 0600);
    if (fd == -1) {
        perror("Erreur lors de la sauvegarde joueurs");
        return -1;
    }
    
    if (write(fd, &nombre_joueurs, sizeof(int)) != sizeof(int) ||
        write(fd, &prochain_id, sizeof(int)) != sizeof(int) ||
        write(fd, joueurs, sizeof(Joueur) * nombre_joueurs) != sizeof(Joueur) * nombre_joueurs) {
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}
