/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int charger_historique() {
    int fd = open(FICHIER_HISTORIQUE, O_RDONLY);
    if (fd == -1) return 0;
    
    if (read(fd, &nombre_historique, sizeof(int)) != sizeof(int) ||
        nombre_historique < 0 || nombre_historique > MAX_HISTORIQUE) {
        close(fd);
        return -1;
    }
    
    if (read(fd, historique, sizeof(Historique) * nombre_historique) != sizeof(Historique) * nombre_historique) {
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}
