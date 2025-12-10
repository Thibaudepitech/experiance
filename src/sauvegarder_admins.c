/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int sauvegarder_admins() {
    int fd = open(FICHIER_ADMINS, O_CREAT | O_WRONLY | O_TRUNC, 0600);
    if (fd == -1) {
        perror("Erreur lors de la sauvegarde admins");
        return -1;
    }
    
    if (write(fd, &nombre_admins, sizeof(int)) != sizeof(int) ||
        write(fd, admins, sizeof(Admin) * nombre_admins) != sizeof(Admin) * nombre_admins) {
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}
