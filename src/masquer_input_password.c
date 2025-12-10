/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#include "../include/my.h"

void masquer_input_password(char *password, int max_len) {
    #ifdef _WIN32
        int i = 0;
        int c;
        while (i < max_len - 1) {
            c = _getch();
            if (c == '\r' || c == '\n') break;
            if (c == 8 && i > 0) {
                i--;
                printf("\b \b");
            } else if (c != 8 && c >= 32) {
                password[i++] = c;
                printf("*");
            }
        }
        password[i] = '\0';
        printf("\n");
    #else
        if (fgets(password, max_len, stdin) != NULL) {
            size_t len = strlen(password);
            if (len > 0 && password[len-1] == '\n') {
                password[len-1] = '\0';
            }
        } else {
            password[0] = '\0';
        }
    #endif
}
