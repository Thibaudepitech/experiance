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

Joueur joueurs[MAX_JOUEURS];
Admin admins[MAX_ADMINS];
Historique historique[MAX_HISTORIQUE];
int nombre_joueurs = 0;
int nombre_admins = 0;
int nombre_historique = 0;
int prochain_id = 1;
int admin_connecte_id = -1;

void hash_password(const char *password, char *hash_output) {
    unsigned long hash = 5381;
    int c;
    const char *str = password;
    
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    
    str = password;
    unsigned long hash2 = 0;
    while ((c = *str++)) {
        hash2 = hash2 * 33 + c;
    }
    
    snprintf(hash_output, TAILLE_HASH, "%016lx%016lx", hash, hash2);
}

int verifier_force_password(const char *password) {
    if (strlen(password) == 0) {
        printf("\n❌ Le mot de passe ne peut pas être vide!\n");
        return 0;
    }
    return 1;
}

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

int admin_est_verrouille(Admin *admin) {
    if (admin->tentatives_echec >= MAX_TENTATIVES) {
        time_t now = time(NULL);
        double secondes = difftime(now, admin->derniere_tentative);
        
        if (secondes < 300) {
            int minutes_restantes = (300 - (int)secondes) / 60 + 1;
            printf("\n🔒 Compte verrouillé! Réessayez dans %d minute(s).\n", minutes_restantes);
            return 1;
        } else {
            admin->tentatives_echec = 0;
        }
    }
    return 0;
}

void effacer_ecran() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pause_ecran() {
    printf("\nAppuyez sur Entrée pour continuer...");
    char c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int lire_entier_securise(int *resultat, int min, int max) {
    char buffer[100];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return 0;
    }
    
    char *endptr;
    long val = strtol(buffer, &endptr, 10);
    
    if (endptr == buffer || *endptr != '\n') {
        return 0;
    }
    
    if (val < min || val > max) {
        return 0;
    }
    
    *resultat = (int)val;
    return 1;
}

int lire_long_long_securise(long long *resultat) {
    char buffer[100];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return 0;
    }
    
    char *ptr = buffer;
    while (*ptr == ' ' || *ptr == '\t') ptr++;
    
    if (*ptr == '\n' || *ptr == '\0') {
        *resultat = 0;
        return 1;
    }
    
    char *endptr;
    long long val = strtoll(ptr, &endptr, 10);
    
    if (endptr == ptr) {
        return 0;
    }

    while (*endptr == ' ' || *endptr == '\t') endptr++;
    if (*endptr != '\n' && *endptr != '\0') {
        return 0;
    }
    
    *resultat = val;
    return 1;
}

int lire_chaine_securise(char *buffer, int taille) {
    if (fgets(buffer, taille, stdin) == NULL) {
        return 0;
    }
    
    buffer[strcspn(buffer, "\n")] = 0;
    
    for (int i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] < 32 && buffer[i] != '\t') {
            return 0;
        }
    }
    
    return 1;
}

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

int trouver_admin_par_pseudo(const char *pseudo) {
    if (pseudo == NULL || strlen(pseudo) == 0) return -1;
    
    for (int i = 0; i < nombre_admins; i++) {
        if (admins[i].actif && strcasecmp(admins[i].pseudo, pseudo) == 0) {
            return i;
        }
    }
    return -1;
}

int ajouter_admin(const char *pseudo, const char *discord, const char *password, int est_maitre) {
    if (pseudo == NULL || discord == NULL || password == NULL) return -1;
    if (strlen(pseudo) == 0 || strlen(discord) == 0 || strlen(password) == 0) return -1;
    
    if (nombre_admins >= MAX_ADMINS) {
        printf("\n❌ Trop d'admins!\n");
        return -1;
    }
    
    if (trouver_admin_par_pseudo(pseudo) != -1) {
        printf("\n❌ Cet admin existe déjà!\n");
        return -1;
    }
    
    if (!verifier_force_password(password)) {
        return -1;
    }
    
    admins[nombre_admins].id = nombre_admins + 1;
    strncpy(admins[nombre_admins].pseudo, pseudo, TAILLE_NOM - 1);
    admins[nombre_admins].pseudo[TAILLE_NOM - 1] = '\0';
    strncpy(admins[nombre_admins].discord, discord, TAILLE_DISCORD - 1);
    admins[nombre_admins].discord[TAILLE_DISCORD - 1] = '\0';
    hash_password(password, admins[nombre_admins].password_hash);
    admins[nombre_admins].actif = 1;
    admins[nombre_admins].tentatives_echec = 0;
    admins[nombre_admins].derniere_tentative = 0;
    admins[nombre_admins].est_maitre = est_maitre;
    nombre_admins++;
    
    sauvegarder_admins();
    return nombre_admins - 1;
}

void initialiser_premier_admin() {
    if (nombre_admins == 0) {
        effacer_ecran();
        printf("\n╔════════════════════════════════════════════════════════════╗\n");
        printf("║         🔐 CONFIGURATION INITIALE - PREMIER ADMIN          ║\n");
        printf("╚════════════════════════════════════════════════════════════╝\n\n");
        printf("⚠️  Première utilisation détectée!\n");
        printf("    Créons le compte MAÎTRE (accès complet).\n\n");
        
        char pseudo[TAILLE_NOM], discord[TAILLE_DISCORD], password[TAILLE_PASSWORD];
        
        printf("Votre pseudo: ");
        if (!lire_chaine_securise(pseudo, sizeof(pseudo)) || strlen(pseudo) == 0) {
            printf("❌ Pseudo invalide!\n");
            exit(1);
        }
        
        printf("Votre pseudo Discord (ex: username#1234): ");
        if (!lire_chaine_securise(discord, sizeof(discord)) || strlen(discord) == 0) {
            printf("❌ Discord invalide!\n");
            exit(1);
        }
        
        printf("\n🔒 Création du mot de passe\n\n");
        
        int password_ok = 0;
        while (!password_ok) {
            printf("Mot de passe: ");
            masquer_input_password(password, sizeof(password));
            
            if (verifier_force_password(password)) {
                char password2[TAILLE_PASSWORD];
                printf("Confirmer le mot de passe: ");
                masquer_input_password(password2, sizeof(password2));
                
                if (strcmp(password, password2) == 0) {
                    password_ok = 1;
                    memset(password2, 0, sizeof(password2));
                } else {
                    printf("\n❌ Les mots de passe ne correspondent pas!\n\n");
                }
            }
        }
        
        if (ajouter_admin(pseudo, discord, password, 1) != -1) {
            admin_connecte_id = 0;
            printf("\n✅ Admin MAÎTRE créé avec succès!\n");
            printf("   ⭐ Vous avez tous les privilèges!\n");
            printf("   Pseudo: %s\n", pseudo);
            printf("   Discord: %s\n", discord);
        } else {
            printf("\n❌ Erreur lors de la création!\n");
            exit(1);
        }
        
        memset(password, 0, sizeof(password));
        pause_ecran();
    }
}

int authentification() {
    effacer_ecran();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                  🔐 AUTHENTIFICATION                       ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    if (nombre_admins == 0) {
        printf("❌ Aucun admin enregistré!\n");
        return -1;
    }
    
    printf("Liste des admins:\n");
    for (int i = 0; i < nombre_admins; i++) {
        if (admins[i].actif) {
            if (admins[i].est_maitre) {
                printf("  ⭐ %s (Discord: %s) [MAÎTRE]\n", admins[i].pseudo, admins[i].discord);
            } else {
                printf("  • %s (Discord: %s)\n", admins[i].pseudo, admins[i].discord);
            }
        }
    }
    
    char pseudo[TAILLE_NOM];
    printf("\nVotre pseudo: ");
    if (!lire_chaine_securise(pseudo, sizeof(pseudo))) {
        printf("\n❌ Entrée invalide!\n");
        pause_ecran();
        return -1;
    }
    
    int idx = trouver_admin_par_pseudo(pseudo);
    if (idx == -1) {
        printf("\n❌ Admin introuvable!\n");
        pause_ecran();
        return -1;
    }
    
    if (admin_est_verrouille(&admins[idx])) {
        pause_ecran();
        return -1;
    }
    
    char password[TAILLE_PASSWORD];
    printf("Mot de passe: ");
    masquer_input_password(password, sizeof(password));
    
    char hash[TAILLE_HASH];
    hash_password(password, hash);
    memset(password, 0, sizeof(password));
    
    if (strcmp(hash, admins[idx].password_hash) == 0) {
        admins[idx].tentatives_echec = 0;
        sauvegarder_admins();
        
        printf("\n✅ Connexion réussie!\n");
        printf("   Bienvenue %s (Discord: %s)\n", admins[idx].pseudo, admins[idx].discord);
        if (admins[idx].est_maitre) {
            printf("   ⭐ Statut: Admin MAÎTRE\n");
        }
        pause_ecran();
        return idx;
    } else {
        admins[idx].tentatives_echec++;
        admins[idx].derniere_tentative = time(NULL);
        sauvegarder_admins();
        
        int restantes = MAX_TENTATIVES - admins[idx].tentatives_echec;
        if (restantes > 0) {
            printf("\n❌ Mot de passe incorrect! (%d tentative(s) restante(s))\n", restantes);
        } else {
            printf("\n🔒 Compte verrouillé pour 5 minutes!\n");
        }
        pause_ecran();
        return -1;
    }
}

void ajouter_historique(const char *action, int joueur_id, const char *joueur_nom, 
                       long long ancien_montant, long long nouveau_montant) {
    if (admin_connecte_id < 0 || admin_connecte_id >= nombre_admins) return;
    if (action == NULL || joueur_nom == NULL) return;
    
    if (nombre_historique >= MAX_HISTORIQUE) {
        for (int i = 0; i < nombre_historique - 1; i++) {
            historique[i] = historique[i + 1];
        }
        nombre_historique--;
    }
    
    historique[nombre_historique].timestamp = time(NULL);
    historique[nombre_historique].admin_id = admins[admin_connecte_id].id;
    strncpy(historique[nombre_historique].admin_pseudo, admins[admin_connecte_id].pseudo, TAILLE_NOM - 1);
    historique[nombre_historique].admin_pseudo[TAILLE_NOM - 1] = '\0';
    strncpy(historique[nombre_historique].admin_discord, admins[admin_connecte_id].discord, TAILLE_DISCORD - 1);
    historique[nombre_historique].admin_discord[TAILLE_DISCORD - 1] = '\0';
    strncpy(historique[nombre_historique].action, action, 199);
    historique[nombre_historique].action[199] = '\0';
    historique[nombre_historique].joueur_id = joueur_id;
    strncpy(historique[nombre_historique].joueur_nom, joueur_nom, TAILLE_NOM - 1);
    historique[nombre_historique].joueur_nom[TAILLE_NOM - 1] = '\0';
    historique[nombre_historique].ancien_montant = ancien_montant;
    historique[nombre_historique].nouveau_montant = nouveau_montant;
    
    nombre_historique++;
    sauvegarder_historique();
}

void afficher_historique() {
    effacer_ecran();
    printf("\n╔════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                            📜 HISTORIQUE DES ACTIONS                           ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════════╝\n\n");
    
    if (nombre_historique == 0) {
        printf("❌ Aucun historique disponible.\n");
        pause_ecran();
        return;
    }
    
    printf("Affichage: (1) Tout (2) Par joueur (3) Par admin: ");
    int choix;
    if (!lire_entier_securise(&choix, 1, 3)) {
        printf("❌ Choix invalide!\n");
        pause_ecran();
        return;
    }
    
    char filtre[TAILLE_NOM] = "";
    if (choix == 2) {
        printf("Nom du joueur: ");
        if (!lire_chaine_securise(filtre, sizeof(filtre))) return;
    } else if (choix == 3) {
        printf("Pseudo de l'admin: ");
        if (!lire_chaine_securise(filtre, sizeof(filtre))) return;
    }
    
    effacer_ecran();
    printf("\n📜 HISTORIQUE\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
    
    int affiche = 0;
    for (int i = nombre_historique - 1; i >= 0; i--) {
        if (choix == 2 && strcasecmp(historique[i].joueur_nom, filtre) != 0) continue;
        if (choix == 3 && strcasecmp(historique[i].admin_pseudo, filtre) != 0) continue;
        
        char time_str[100];
        struct tm *tm_info = localtime(&historique[i].timestamp);
        if (tm_info == NULL) continue;
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);
        
        printf("🕐 %s\n", time_str);
        printf("👤 Admin: %s (Discord: %s)\n", 
               historique[i].admin_pseudo, historique[i].admin_discord);
        printf("⚡ Action: %s\n", historique[i].action);
        printf("🎮 Joueur: #%d %s\n", historique[i].joueur_id, historique[i].joueur_nom);
        
        if (historique[i].ancien_montant != historique[i].nouveau_montant) {
            long long diff = historique[i].nouveau_montant - historique[i].ancien_montant;
            printf("💰 Montant: %lld€ → %lld€ (%+lld€)\n", 
                   historique[i].ancien_montant, historique[i].nouveau_montant, diff);
        }
        
        printf("────────────────────────────────────────────────────────────────────────────────\n");
        affiche++;
    }
    
    printf("\n📊 %d action(s) affichée(s)\n", affiche);
    pause_ecran();
}

int trouver_joueur(const char *nom) {
    if (nom == NULL || strlen(nom) == 0) return -1;
    
    for (int i = 0; i < nombre_joueurs; i++) {
        if (joueurs[i].actif && strcasecmp(joueurs[i].nom, nom) == 0) {
            return i;
        }
    }
    return -1;
}

int trouver_joueur_par_id(int id) {
    if (id < 1) return -1;
    
    for (int i = 0; i < nombre_joueurs; i++) {
        if (joueurs[i].actif && joueurs[i].id == id) {
            return i;
        }
    }
    return -1;
}

int trouver_slot_libre() {
    for (int id = 1; id < prochain_id; id++) {
        int trouve = 0;
        for (int i = 0; i < nombre_joueurs; i++) {
            if (joueurs[i].id == id) {
                trouve = 1;
                break;
            }
        }
        if (!trouve) {
            return id;
        }
    }
    return prochain_id++;
}

int ajouter_joueur(const char *nom, long long argent) {
    if (nom == NULL || strlen(nom) == 0) {
        printf("\n❌ Nom invalide!\n");
        return -1;
    }
    
    if (nombre_joueurs >= MAX_JOUEURS) {
        printf("\n❌ Base de données pleine! Maximum %d joueurs.\n", MAX_JOUEURS);
        return -1;
    }
    
    if (trouver_joueur(nom) != -1) {
        printf("\n❌ Le joueur '%s' existe déjà!\n", nom);
        return -1;
    }
    
    int nouvel_id = trouver_slot_libre();
    
    joueurs[nombre_joueurs].id = nouvel_id;
    strncpy(joueurs[nombre_joueurs].nom, nom, TAILLE_NOM - 1);
    joueurs[nombre_joueurs].nom[TAILLE_NOM - 1] = '\0';
    joueurs[nombre_joueurs].argent = argent;
    joueurs[nombre_joueurs].actif = 1;
    joueurs[nombre_joueurs].note[0] = '\0';
    nombre_joueurs++;
    
    char action[200];
    snprintf(action, sizeof(action), "Ajout du joueur avec %lld€", argent);
    ajouter_historique(action, nouvel_id, nom, 0, argent);
    
    printf("\n✅ Joueur #%d '%s' ajouté avec %lld€\n", nouvel_id, nom, argent);
    sauvegarder_db();
    return 0;
}

void afficher_joueurs() {
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                BASE DE DONNÉES - JOUEURS                   ║\n");
    printf("╠════════════╦═══════════════════════════╦═══════════════════╣\n");
    printf("║ ID         ║ Nom                       ║ Argent            ║\n");
    printf("╠════════════╬═══════════════════════════╬═══════════════════╣\n");
    
    if (nombre_joueurs == 0) {
        printf("╠════════════╩═══════════════════════════╩═══════════════════╣\n");
        printf("║    Aucun joueur enregistré                                 ║\n");
        printf("╚════════════════════════════════════════════════════════════╝\n");
        return;
    }
    
    int actifs = 0;
    long long total_argent = 0;
    for (int i = 0; i < nombre_joueurs; i++) {
        if (joueurs[i].actif) {
            printf("║ %-2d         ║ %-25s ║   %14lld€ ║\n", 
                   joueurs[i].id, joueurs[i].nom, joueurs[i].argent);
            actifs++;
            total_argent += joueurs[i].argent;
        }
    }
    
    printf("╠════════════╩═══════════════════════════╩═══════════════════╣\n");
    printf("║ Total: %4d joueur(s)               Total: %14lld€ ║\n", actifs, total_argent);
    printf("╚════════════════════════════════════════════════════════════╝\n");
}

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

void modifier_multiple_rapide() {
    effacer_ecran();
    afficher_joueurs();
    
    printf("\n💰 MODIFICATION RAPIDE D'ARGENT\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
    printf("💡 Utilisez:\n");
    printf("   • IDs (ex: 1,2,3)\n");
    printf("   • Noms avec * (ex: Ali*,Bob*)\n");
    printf("   • 'tous' pour tous les joueurs\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
    
    char buffer[512];
    printf("Sélection: ");
    if (!lire_chaine_securise(buffer, sizeof(buffer))) return;
    
    int indices[MAX_JOUEURS];
    int count = parser_selection(buffer, indices, MAX_JOUEURS);
    
    if (count == 0) {
        printf("\n❌ Aucun joueur sélectionné!\n");
        pause_ecran();
        return;
    }
    
    printf("\n📋 %d joueur(s) sélectionné(s):\n", count);
    for (int i = 0; i < count; i++) {
        printf("   #%d %s (%lld€)\n", joueurs[indices[i]].id, 
               joueurs[indices[i]].nom, joueurs[indices[i]].argent);
    }
    
    long long montant;
    printf("\nMontant à ajouter/retirer: ");
    if (!lire_long_long_securise(&montant)) {
        printf("❌ Montant invalide!\n");
        pause_ecran();
        return;
    }
    
    printf("\n✨ Application...\n");
    for (int i = 0; i < count; i++) {
        long long ancien = joueurs[indices[i]].argent;
        joueurs[indices[i]].argent += montant;
        
        char action[200];
        if (montant >= 0) {
            snprintf(action, sizeof(action), "Ajout de %lld€", montant);
        } else {
            snprintf(action, sizeof(action), "Retrait de %lld€", -montant);
        }
        ajouter_historique(action, joueurs[indices[i]].id, joueurs[indices[i]].nom, 
                          ancien, joueurs[indices[i]].argent);
        
        printf("   ✓ #%d %-20s %+lld€ → %lld€\n", 
               joueurs[indices[i]].id, joueurs[indices[i]].nom, 
               montant, joueurs[indices[i]].argent);
    }
    
    sauvegarder_db();
    printf("\n✅ %d joueur(s) modifié(s)!\n", count);
    pause_ecran();
}

void ajouter_rapide() {
    effacer_ecran();
    printf("\n➕ AJOUT RAPIDE DE JOUEUR\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
    
    char nom[TAILLE_NOM];
    printf("Nom du joueur: ");
    if (!lire_chaine_securise(nom, sizeof(nom)) || strlen(nom) == 0) {
        printf("❌ Nom invalide!\n");
        pause_ecran();
        return;
    }
    
    long long argent;
    printf("Argent initial (Entrée = 0€): ");
    if (!lire_long_long_securise(&argent)) {
        printf("❌ Montant invalide!\n");
        pause_ecran();
        return;
    }
    
    ajouter_joueur(nom, argent);
    pause_ecran();
}

void gerer_admins() {
    if (!admins[admin_connecte_id].est_maitre) {
        effacer_ecran();
        printf("\n╔════════════════════════════════════════════════════════════╗\n");
        printf("║                  ⛔ ACCÈS REFUSÉ                           ║\n");
        printf("╚════════════════════════════════════════════════════════════╝\n\n");
        printf("❌ Seul l'admin MAÎTRE peut gérer les autres admins!\n");
        pause_ecran();
        return;
    }
    
    while (1) {
        effacer_ecran();
        printf("\n╔════════════════════════════════════════════════════════════╗\n");
        printf("║                  👥 GESTION DES ADMINS                     ║\n");
        printf("╚════════════════════════════════════════════════════════════╝\n\n");
        
        printf("Liste des admins:\n");
        for (int i = 0; i < nombre_admins; i++) {
            if (admins[i].actif) {
                if (admins[i].est_maitre) {
                    printf("  #%d ⭐ %s (Discord: %s) [MAÎTRE]\n", 
                           admins[i].id, admins[i].pseudo, admins[i].discord);
                } else {
                    printf("  #%d %s (Discord: %s)\n", 
                           admins[i].id, admins[i].pseudo, admins[i].discord);
                }
            }
        }
        
        printf("\n1️⃣  Ajouter un admin\n");
        printf("2️⃣  Supprimer un admin\n");
        printf("3️⃣  Changer mon mot de passe\n");
        printf("4️⃣  Changer le mot de passe d'un autre admin\n");
        printf("0️⃣  Retour\n\n");
        printf("➤ Choix: ");
        
        int choix;
        if (!lire_entier_securise(&choix, 0, 4)) {
            printf("❌ Choix invalide!\n");
            pause_ecran();
            continue;
        }
        
        if (choix == 0) break;
        
        if (choix == 1) {
            char pseudo[TAILLE_NOM], discord[TAILLE_DISCORD], password[TAILLE_PASSWORD];
            printf("\nPseudo du nouvel admin: ");
            if (!lire_chaine_securise(pseudo, sizeof(pseudo)) || strlen(pseudo) == 0) {
                printf("❌ Pseudo invalide!\n");
                pause_ecran();
                continue;
            }
            
            printf("Pseudo Discord: ");
            if (!lire_chaine_securise(discord, sizeof(discord)) || strlen(discord) == 0) {
                printf("❌ Discord invalide!\n");
                pause_ecran();
                continue;
            }
            
            printf("\n🔒 Création du mot de passe\n\n");
            
            int password_ok = 0;
            while (!password_ok) {
                printf("Mot de passe: ");
                masquer_input_password(password, sizeof(password));
                
                if (verifier_force_password(password)) {
                    char password2[TAILLE_PASSWORD];
                    printf("Confirmer le mot de passe: ");
                    masquer_input_password(password2, sizeof(password2));
                    
                    if (strcmp(password, password2) == 0) {
                        password_ok = 1;
                        memset(password2, 0, sizeof(password2));
                    } else {
                        printf("\n❌ Les mots de passe ne correspondent pas!\n\n");
                    }
                }
            }
            
            if (ajouter_admin(pseudo, discord, password, 0) != -1) {
                printf("\n✅ Admin ajouté!\n");
            }
            memset(password, 0, sizeof(password));
            pause_ecran();
        }
        else if (choix == 2) {
            char pseudo[TAILLE_NOM];
            printf("\nPseudo de l'admin à supprimer: ");
            if (!lire_chaine_securise(pseudo, sizeof(pseudo))) continue;
            
            int idx = trouver_admin_par_pseudo(pseudo);
            if (idx != -1) {
                if (nombre_admins == 1) {
                    printf("\n❌ Impossible de supprimer le dernier admin!\n");
                } else if (idx == admin_connecte_id) {
                    printf("\n❌ Impossible de supprimer votre propre compte!\n");
                } else {
                    admins[idx].actif = 0;
                    sauvegarder_admins();
                    printf("\n✅ Admin supprimé!\n");
                }
            } else {
                printf("\n❌ Admin introuvable!\n");
            }
            pause_ecran();
        }
        else if (choix == 3) {
            printf("\n🔒 Changement de mot de passe pour: %s\n\n", admins[admin_connecte_id].pseudo);
            
            char ancien_pwd[TAILLE_PASSWORD], nouveau_pwd[TAILLE_PASSWORD];
            printf("Ancien mot de passe: ");
            masquer_input_password(ancien_pwd, sizeof(ancien_pwd));
            
            char hash[TAILLE_HASH];
            hash_password(ancien_pwd, hash);
            memset(ancien_pwd, 0, sizeof(ancien_pwd));
            
            if (strcmp(hash, admins[admin_connecte_id].password_hash) != 0) {
                printf("\n❌ Ancien mot de passe incorrect!\n");
                pause_ecran();
                continue;
            }
            
            printf("\n🔒 Nouveau mot de passe\n\n");
            
            int password_ok = 0;
            while (!password_ok) {
                printf("Nouveau mot de passe: ");
                masquer_input_password(nouveau_pwd, sizeof(nouveau_pwd));
                
                if (verifier_force_password(nouveau_pwd)) {
                    char password2[TAILLE_PASSWORD];
                    printf("Confirmer le nouveau mot de passe: ");
                    masquer_input_password(password2, sizeof(password2));
                    
                    if (strcmp(nouveau_pwd, password2) == 0) {
                        password_ok = 1;
                        memset(password2, 0, sizeof(password2));
                    } else {
                        printf("\n❌ Les mots de passe ne correspondent pas!\n\n");
                    }
                }
            }
            
            hash_password(nouveau_pwd, admins[admin_connecte_id].password_hash);
            memset(nouveau_pwd, 0, sizeof(nouveau_pwd));
            sauvegarder_admins();
            
            printf("\n✅ Mot de passe changé avec succès!\n");
            pause_ecran();
        }
        else if (choix == 4) {
            char pseudo[TAILLE_NOM];
            printf("\nPseudo de l'admin dont vous voulez changer le mot de passe: ");
            if (!lire_chaine_securise(pseudo, sizeof(pseudo))) continue;
            
            int idx = trouver_admin_par_pseudo(pseudo);
            if (idx == -1) {
                printf("\n❌ Admin introuvable!\n");
                pause_ecran();
                continue;
            }
            
            if (idx == admin_connecte_id) {
                printf("\n❌ Utilisez l'option 3 pour changer votre propre mot de passe!\n");
                pause_ecran();
                continue;
            }
            
            printf("\n🔒 Changement de mot de passe pour: %s (Discord: %s)\n\n", 
                   admins[idx].pseudo, admins[idx].discord);
            
            char nouveau_pwd[TAILLE_PASSWORD];
            int password_ok = 0;
            while (!password_ok) {
                printf("Nouveau mot de passe: ");
                masquer_input_password(nouveau_pwd, sizeof(nouveau_pwd));
                
                if (verifier_force_password(nouveau_pwd)) {
                    char password2[TAILLE_PASSWORD];
                    printf("Confirmer le nouveau mot de passe: ");
                    masquer_input_password(password2, sizeof(password2));
                    
                    if (strcmp(nouveau_pwd, password2) == 0) {
                        password_ok = 1;
                        memset(password2, 0, sizeof(password2));
                    } else {
                        printf("\n❌ Les mots de passe ne correspondent pas!\n\n");
                    }
                }
            }
            
            hash_password(nouveau_pwd, admins[idx].password_hash);
            memset(nouveau_pwd, 0, sizeof(nouveau_pwd));
            
            admins[idx].tentatives_echec = 0;
            admins[idx].derniere_tentative = 0;
            
            sauvegarder_admins();
            
            printf("\n✅ Mot de passe changé avec succès pour %s!\n", admins[idx].pseudo);
            printf("   Les tentatives échouées ont été réinitialisées.\n");
            pause_ecran();
        }
    }
}

void afficher_menu() {
    effacer_ecran();
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║             💰 GESTIONNAIRE DE JOUEURS 💰                  ║\n");
    printf("║                                                            ║\n");
    printf("║  👤 Connecté: %-30s               ║\n", admins[admin_connecte_id].pseudo);
    printf("║  💬 Discord: %-31s               ║\n", admins[admin_connecte_id].discord);
    if (admins[admin_connecte_id].est_maitre) {
        printf("║  ⭐ Statut: ADMIN MAÎTRE                                   ║\n");
    }
    printf("╚════════════════════════════════════════════════════════════╝\n");
    
    afficher_joueurs();
    
    printf("\n┌────────────────────────────────────────────────────────────┐\n");
    printf("│  1️⃣  Ajouter un joueur                                      │\n");
    printf("│  2️⃣  Add/Supp de l'argent (plusieurs joueurs)               │\n");
    printf("│  3️⃣  Modifier l'argent d'un seul joueur                     │\n");
    printf("│  4️⃣  Modifier la note d'un joueur                           │\n");
    printf("│  5️⃣  Supprimer un joueur                                    │\n");
    printf("│  6️⃣  Statistiques                                           │\n");
    printf("│  7️⃣  📜 Voir l'historique                                   │\n");
    
    if (admins[admin_connecte_id].est_maitre) {
        printf("│  8️⃣  ⭐ Gérer les admins                                    │\n");
    } else {
        printf("│  8️⃣  👥 Changer mon mot de passe                            │\n");
    }
    
    printf("│  0️⃣  Quitter                                                │\n");
    printf("└────────────────────────────────────────────────────────────┘\n");
    printf("\n➤ Votre choix: ");
}

int main() {
    if (charger_db() < 0) {
        printf("⚠️  Erreur lors du chargement de la base joueurs!\n");
    }
    if (charger_admins() < 0) {
        printf("⚠️  Erreur lors du chargement des admins!\n");
    }
    if (charger_historique() < 0) {
        printf("⚠️  Erreur lors du chargement de l'historique!\n");
    }
    
    initialiser_premier_admin();
    
    if (nombre_admins > 0) {
        int tentatives = 0;
        while (tentatives < 3) {
            admin_connecte_id = authentification();
            if (admin_connecte_id != -1) break;
            tentatives++;
        }
        
        if (admin_connecte_id == -1) {
            printf("\n❌ Trop de tentatives échouées!\n");
            return 1;
        }
    }
    
    int choix;
    while (1) {
        afficher_menu();
        
        if (!lire_entier_securise(&choix, 0, 8)) {
            printf("\n❌ Choix invalide!\n");
            pause_ecran();
            continue;
        }
        
        switch (choix) {
            case 1:
                ajouter_rapide();
                break;
                
            case 2:
                modifier_multiple_rapide();
                break;
                
            case 3: {
                effacer_ecran();
                afficher_joueurs();
                printf("\n✏️  MODIFICATION D'UN JOUEUR\n");
                printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
                
                char buffer[TAILLE_NOM];
                printf("Nom ou ID du joueur: ");
                if (!lire_chaine_securise(buffer, sizeof(buffer))) break;
                
                int idx = -1;
                if (isdigit(buffer[0])) {
                    idx = trouver_joueur_par_id(atoi(buffer));
                } else {
                    idx = trouver_joueur(buffer);
                }
                
                if (idx == -1) {
                    printf("\n❌ Joueur introuvable!\n");
                    pause_ecran();
                    break;
                }
                
                long long ancien = joueurs[idx].argent;
                printf("\nJoueur: #%d %s (actuellement: %lld€)\n", 
                       joueurs[idx].id, joueurs[idx].nom, ancien);
                
                long long montant;
                printf("Nouveau montant: ");
                if (lire_long_long_securise(&montant)) {
                    joueurs[idx].argent = montant;
                    
                    char action[200];
                    snprintf(action, sizeof(action), "Modification directe du montant");
                    ajouter_historique(action, joueurs[idx].id, joueurs[idx].nom, 
                                      ancien, montant);
                    
                    sauvegarder_db();
                    printf("\n✅ Argent modifié: %lld€\n", montant);
                } else {
                    printf("\n❌ Montant invalide!\n");
                }
                pause_ecran();
                break;
            }
                
            case 4: {
                effacer_ecran();
                afficher_joueurs();
                printf("\n📝 MODIFICATION DE NOTE\n");
                printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
                
                char buffer[TAILLE_NOM];
                printf("Nom ou ID du joueur: ");
                if (!lire_chaine_securise(buffer, sizeof(buffer))) break;
                
                int idx = -1;
                if (isdigit(buffer[0])) {
                    idx = trouver_joueur_par_id(atoi(buffer));
                } else {
                    idx = trouver_joueur(buffer);
                }
                
                if (idx == -1) {
                    printf("\n❌ Joueur introuvable!\n");
                    pause_ecran();
                    break;
                }
                
                printf("\nJoueur: #%d %s (%lld€)\n", 
                       joueurs[idx].id, joueurs[idx].nom, joueurs[idx].argent);
                
                if (strlen(joueurs[idx].note) > 0) {
                    printf("Note actuelle: %s\n\n", joueurs[idx].note);
                } else {
                    printf("Aucune note actuellement.\n\n");
                }
                
                printf("Nouvelle note (Entrée = effacer): ");
                char note[TAILLE_NOTE];
                if (!lire_chaine_securise(note, sizeof(note))) break;
                
                strncpy(joueurs[idx].note, note, TAILLE_NOTE - 1);
                joueurs[idx].note[TAILLE_NOTE - 1] = '\0';
                
                char action[200];
                if (strlen(note) > 0) {
                    snprintf(action, sizeof(action), "Modification de la note");
                } else {
                    snprintf(action, sizeof(action), "Suppression de la note");
                }
                ajouter_historique(action, joueurs[idx].id, joueurs[idx].nom, 
                                  joueurs[idx].argent, joueurs[idx].argent);
                
                sauvegarder_db();
                
                if (strlen(note) > 0) {
                    printf("\n✅ Note mise à jour!\n");
                } else {
                    printf("\n✅ Note effacée!\n");
                }
                
                pause_ecran();
                break;
            }
                
            case 5: {
                effacer_ecran();
                afficher_joueurs();
                printf("\n🗑️  SUPPRESSION D'UN JOUEUR\n");
                printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
                
                char buffer[TAILLE_NOM];
                printf("Nom ou ID du joueur: ");
                if (!lire_chaine_securise(buffer, sizeof(buffer))) break;
                
                int idx = -1;
                if (isdigit(buffer[0])) {
                    idx = trouver_joueur_par_id(atoi(buffer));
                } else {
                    idx = trouver_joueur(buffer);
                }
                
                if (idx == -1) {
                    printf("\n❌ Joueur introuvable!\n");
                    pause_ecran();
                    break;
                }
                
                printf("\n⚠️  Supprimer: #%d %s (%lld€)\n", 
                       joueurs[idx].id, joueurs[idx].nom, joueurs[idx].argent);
                printf("Confirmer (o/n): ");
                
                char confirm[10];
                if (lire_chaine_securise(confirm, sizeof(confirm))) {
                    if (confirm[0] == 'o' || confirm[0] == 'O') {
                        char action[200];
                        snprintf(action, sizeof(action), "Suppression du joueur");
                        ajouter_historique(action, joueurs[idx].id, joueurs[idx].nom, 
                                          joueurs[idx].argent, 0);
                        
                        joueurs[idx].actif = 0;
                        sauvegarder_db();
                        printf("\n✅ Joueur supprimé!\n");
                    } else {
                        printf("\n❌ Suppression annulée.\n");
                    }
                }
                pause_ecran();
                break;
            }
                
            case 6: {
                effacer_ecran();
                
                if (nombre_joueurs == 0) {
                    printf("\n❌ Aucune statistique disponible.\n");
                    pause_ecran();
                    break;
                }
                
                int actifs = 0;
                long long total = 0, max = LLONG_MIN, min = LLONG_MAX;
                int idx_riche = -1, idx_pauvre = -1;
                
                for (int i = 0; i < nombre_joueurs; i++) {
                    if (joueurs[i].actif) {
                        actifs++;
                        total += joueurs[i].argent;
                        if (joueurs[i].argent > max) {
                            max = joueurs[i].argent;
                            idx_riche = i;
                        }
                        if (joueurs[i].argent < min) {
                            min = joueurs[i].argent;
                            idx_pauvre = i;
                        }
                    }
                }
                
                if (actifs == 0) {
                    printf("\n❌ Aucun joueur actif.\n");
                    pause_ecran();
                    break;
                }
                
                printf("\n╔═══════════════════════════════════════════════════════╗\n");
                printf("║                   STATISTIQUES                        ║\n");
                printf("╚═══════════════════════════════════════════════════════╝\n\n");
                printf("  👥 Nombre de joueurs: %d\n", actifs);
                printf("  💰 Argent total:      %lld€\n", total);
                printf("  📊 Moyenne:           %lld€\n", total / actifs);
                printf("  🏆 Plus riche:        #%d %s (%lld€)\n", 
                       joueurs[idx_riche].id, joueurs[idx_riche].nom, max);
                printf("  📉 Plus pauvre:       #%d %s (%lld€)\n\n", 
                       joueurs[idx_pauvre].id, joueurs[idx_pauvre].nom, min);
                
                pause_ecran();
                break;
            }
                
            case 7:
                afficher_historique();
                break;
                
            case 8:
                if (admins[admin_connecte_id].est_maitre) {
                    gerer_admins();
                } else {
                    effacer_ecran();
                    printf("\n🔒 Changement de mot de passe pour: %s\n\n", admins[admin_connecte_id].pseudo);
                    
                    char ancien_pwd[TAILLE_PASSWORD], nouveau_pwd[TAILLE_PASSWORD];
                    printf("Ancien mot de passe: ");
                    masquer_input_password(ancien_pwd, sizeof(ancien_pwd));
                    
                    char hash[TAILLE_HASH];
                    hash_password(ancien_pwd, hash);
                    memset(ancien_pwd, 0, sizeof(ancien_pwd));
                    
                    if (strcmp(hash, admins[admin_connecte_id].password_hash) != 0) {
                        printf("\n❌ Ancien mot de passe incorrect!\n");
                        pause_ecran();
                        break;
                    }
                    
                    printf("\n🔒 Nouveau mot de passe\n\n");

                    int password_ok = 0;
                    while (!password_ok) {
                        printf("Nouveau mot de passe: ");
                        masquer_input_password(nouveau_pwd, sizeof(nouveau_pwd));
                        
                        if (verifier_force_password(nouveau_pwd)) {
                            char password2[TAILLE_PASSWORD];
                            printf("Confirmer le nouveau mot de passe: ");
                            masquer_input_password(password2, sizeof(password2));
                            
                            if (strcmp(nouveau_pwd, password2) == 0) {
                                password_ok = 1;
                                memset(password2, 0, sizeof(password2));
                            } else {
                                printf("\n❌ Les mots de passe ne correspondent pas!\n\n");
                            }
                        }
                    }
                    
                    hash_password(nouveau_pwd, admins[admin_connecte_id].password_hash);
                    memset(nouveau_pwd, 0, sizeof(nouveau_pwd));
                    sauvegarder_admins();
                    
                    printf("\n✅ Mot de passe changé avec succès!\n");
                    pause_ecran();
                }
                break;
                
            case 0:
                effacer_ecran();
                printf("\n✅ Données sauvegardées. Au revoir! 👋\n\n");
                return 0;
                
            default:
                printf("\n❌ Choix invalide!\n");
                pause_ecran();
        }
    }

    return 0;
}
