/*
** EPITECH PROJECT, 2025
** thibaud
** File description:
** jsp
*/

#ifndef MY_H
    #define MY_H

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <fcntl.h>
    #include <unistd.h>
    #include <sys/stat.h>
    #include <ctype.h>
    #include <time.h>
    #include <limits.h>

    #define MAX_JOUEURS 100
    #define MAX_ADMINS 20
    #define MAX_HISTORIQUE 1000
    #define TAILLE_NOM 50
    #define TAILLE_NOTE 500
    #define TAILLE_DISCORD 50
    #define TAILLE_PASSWORD 128
    #define TAILLE_HASH 65
    #define MAX_TENTATIVES 3
    #define FICHIER_DB "joueurs.dat"
    #define FICHIER_ADMINS "admins.dat"
    #define FICHIER_HISTORIQUE "historique.dat"

    typedef struct {
    int id;
    char nom[TAILLE_NOM];
    long long argent;
    int actif;
    char note[TAILLE_NOTE];
    } Joueur;

    typedef struct {
        int id;
        char pseudo[TAILLE_NOM];
        char discord[TAILLE_DISCORD];
        char password_hash[TAILLE_HASH];
        int actif;
        int tentatives_echec;
        time_t derniere_tentative;
        int est_maitre;
    } Admin;

    typedef struct {
        time_t timestamp;
        int admin_id;
        char admin_pseudo[TAILLE_NOM];
        char admin_discord[TAILLE_DISCORD];
        char action[200];
        int joueur_id;
        char joueur_nom[TAILLE_NOM];
        long long ancien_montant;
        long long nouveau_montant;
    } Historique;

    extern Joueur joueurs[MAX_JOUEURS];
    extern Admin admins[MAX_ADMINS];
    extern Historique historique[MAX_HISTORIQUE];
    extern int nombre_joueurs;
    extern int nombre_admins;
    extern int nombre_historique;
    extern int prochain_id;
    extern int admin_connecte_id;

int admin_est_verrouille(Admin *admin);
void afficher_historique(void);
void afficher_joueurs(void);
void afficher_menu(void);
int ajouter_admin(const char *pseudo, const char *discord, const char *password, int est_maitre);
void ajouter_historique(const char *action, int joueur_id, const char *joueur_nom,
    long long ancien_montant, long long nouveau_montant);
int ajouter_joueur(const char *nom, long long argent);
void ajouter_rapide(void);
int authentification(void);
int charger_admins(void);
int charger_db(void);
int charger_historique(void);
void effacer_ecran(void);
void gerer_admins(void);
void hash_password(const char *password, char *hash_output);
void initialiser_premier_admin(void);
int lire_chaine_securise(char *buffer, int taille);
int lire_entier_securise(int *resultat, int min, int max);
int lire_long_long_securise(long long *resultat);
void masquer_input_password(char *password, int max_len);
void modifier_multiple_rapide(void);
int parser_selection(const char *input, int indices[], int max_indices);
void pause_ecran(void);
int sauvegarder_admins(void);
int sauvegarder_db(void);
int sauvegarder_historique(void);
int trouver_admin_par_pseudo(const char *pseudo);
int trouver_correspondances(const char *prefixe, int resultats[], int max_resultats);
int trouver_joueur_par_id(int id);
int trouver_joueur(const char *nom);
int trouver_slot_libre(void);
int verifier_force_password(const char *password);
#endif