##
## EPITECH PROJECT, 2025
## makefile
## File description:
## makefile printf
##

SRC	=	src/admin_est_verrouille.c	\
		src/ajouter_rapide.c	\
		src/hash_password.c	\
		src/parser_selection.c	\
		src/trouver_joueur.c	\
		src/afficher_historique.c	\
		src/authentification.c	\
		src/initialiser_premier_admin.c	\
		src/pause_ecran.c	\
		src/trouver_joueur_par_id.c	\
		src/afficher_joueurs.c	\
		src/charger_admins.c	\
		src/lire_chaine_securise.c	\
		src/sauvegarder_admins.c	\
		src/trouver_slot_libre.c	\
		src/afficher_menu.c	\
		src/charger_db.c	\
		src/lire_entier_securise.c	\
		src/sauvegarder_db.c	\
		src/verifier_force_password.c	\
		src/ajouter_admin.c	\
		src/charger_historique.c	\
		src/lire_long_long_securise.c	\
		src/sauvegarder_historique.c	\
		src/ajouter_historique.c	\
		src/effacer_ecran.c	\
		src/masquer_input_password.c	\
		src/trouver_admin_par_pseudo.c	\
		src/ajouter_joueur.c	\
		src/gerer_admins.c	\
		src/modifier_multiple_rapide.c	\
		src/trouver_correspondances.c \


OBJ	=	$(SRC:.c=.o)

NAME	=	my_dase

all:	$(OBJ)
	ar rcs ./libmy.a $(OBJ)
	cc -o $(NAME) -I./include/ -L./ -lmy

clean:
	rm $(OBJ)
	rm $(NAME)
	rm *.a

fclean:	clean

re:	fclean all
