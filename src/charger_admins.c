/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

int charger_admins() {
    int fd = open(FICHIER_ADMINS, O_RDONLY);
    if (fd == -1) return 0;
    
    if (read(fd, &nombre_admins, sizeof(int)) != sizeof(int) ||
        nombre_admins < 0 || nombre_admins > MAX_ADMINS) {
        close(fd);
        return -1;
    }
    
    if (read(fd, admins, sizeof(Admin) * nombre_admins) != sizeof(Admin) * nombre_admins) {
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}
