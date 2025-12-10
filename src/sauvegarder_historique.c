/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int sauvegarder_historique() {
    int fd = open(FICHIER_HISTORIQUE, O_CREAT | O_WRONLY | O_TRUNC, 0600);
    if (fd == -1) {
        perror("Erreur lors de la sauvegarde historique");
        return -1;
    }
    
    if (write(fd, &nombre_historique, sizeof(int)) != sizeof(int) ||
        write(fd, historique, sizeof(Historique) * nombre_historique) != sizeof(Historique) * nombre_historique) {
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}
