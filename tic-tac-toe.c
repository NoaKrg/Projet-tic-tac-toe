#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include "tic-tac-toe.h"

void play_game(void)
{
    char plateau[9];
    int position;
    int i;
    int tour; // 0 = joueur, 1 = ordinateur
    char input[100]; // Buffer pour la saisie
    
    // Initialisation du plateau VIDE
    for (i = 0; i < 9; i++) {
        plateau[i] = ' ';
    }
    
    // Initialisation pour l'aléatoire
    srand(time(NULL));
    
    // Lancer la pièce pour savoir qui commence
    int piece = rand() % 2; // 0 = pile, 1 = face
    
    system("clear");
    printf("=== LANCEMENT DE LA PIECE ===\n");
    printf("Pile = Vous commencez\n");
    printf("Face = Ordinateur commence\n");
    printf("Lancement...\n");
    sleep(2);
    
    if (piece == 0) {
        printf("🎉 PILE! Vous commencez!\n");
        tour = 0;
    } else {
        printf("💻 FACE! L'ordinateur commence!\n");
        tour = 1;
    }
    sleep(2);
    
    printf("\n=== DEBUT DE LA PARTIE ===\n");
    sleep(2);
    
    while (1) {
        // Affichage du plateau
        system("clear");
        printf("\n  MORPION\n\n");
        printf(" %c | %c | %c \n", plateau[0], plateau[1], plateau[2]);
        printf("-----------\n");
        printf(" %c | %c | %c \n", plateau[3], plateau[4], plateau[5]);
        printf("-----------\n");
        printf(" %c | %c | %c \n", plateau[6], plateau[7], plateau[8]);
        printf("\n");
        
        if (tour == 0) { // Tour du joueur
            printf("🎮 VOTRE TOUR\n");
            
            while (1) {
                printf("Choisissez une case (0-8): ");
                
                // Lire l'entrée complète
                if (fgets(input, sizeof(input), stdin) == NULL) {
                    printf("❌ Erreur de saisie!\n");
                    continue;
                }
                
                // Vérifier si c'est un nombre valide
                if (sscanf(input, "%d", &position) != 1) {
                    printf("❌ Erreur! Veuillez entrer un nombre entre 0 et 8.\n");
                    sleep(1);
                    system("clear");
                    // Réafficher le plateau
                    printf("\n  MORPION\n\n");
                    printf(" %c | %c | %c \n", plateau[0], plateau[1], plateau[2]);
                    printf("-----------\n");
                    printf(" %c | %c | %c \n", plateau[3], plateau[4], plateau[5]);
                    printf("-----------\n");
                    printf(" %c | %c | %c \n", plateau[6], plateau[7], plateau[8]);
                    printf("\n");
                    printf("🎮 VOTRE TOUR\n");
                    continue;
                }
                
                // Vérifier les limites
                if (position < 0 || position > 8) {
                    printf("❌ Erreur! Choisissez entre 0 et 8.\n");
                    sleep(1);
                    system("clear");
                    // Réafficher le plateau
                    printf("\n  MORPION\n\n");
                    printf(" %c | %c | %c \n", plateau[0], plateau[1], plateau[2]);
                    printf("-----------\n");
                    printf(" %c | %c | %c \n", plateau[3], plateau[4], plateau[5]);
                    printf("-----------\n");
                    printf(" %c | %c | %c \n", plateau[6], plateau[7], plateau[8]);
                    printf("\n");
                    printf("🎮 VOTRE TOUR\n");
                    continue;
                }
                
                // Vérifier case libre
                if (plateau[position] != ' ') {
                    printf("❌ Case déjà occupée!\n");
                    sleep(1);
                    system("clear");
                    // Réafficher le plateau
                    printf("\n  MORPION\n\n");
                    printf(" %c | %c | %c \n", plateau[0], plateau[1], plateau[2]);
                    printf("-----------\n");
                    printf(" %c | %c | %c \n", plateau[3], plateau[4], plateau[5]);
                    printf("-----------\n");
                    printf(" %c | %c | %c \n", plateau[6], plateau[7], plateau[8]);
                    printf("\n");
                    printf("🎮 VOTRE TOUR\n");
                    continue;
                }
                
                // Si tout est bon, sortir de la boucle de saisie
                break;
            }
            
            plateau[position] = 'X';
        }
        else { // Tour de l'ordinateur
            printf("💻 TOUR DE L'ORDINATEUR\n");
            sleep(1);
            printf("L'ordinateur réfléchit...\n");
            sleep(2);
            
            // CHOIX ALEATOIRE parmi les cases libres
            int cases_libres[9];
            int nb_cases_libres = 0;
            
            // Récupérer toutes les cases libres
            for (i = 0; i < 9; i++) {
                if (plateau[i] == ' ') {
                    cases_libres[nb_cases_libres] = i;
                    nb_cases_libres++;
                }
            }
            
            // Choisir une case libre au hasard
            if (nb_cases_libres > 0) {
                int choix_aleatoire = rand() % nb_cases_libres;
                position = cases_libres[choix_aleatoire];
                plateau[position] = 'O';
                printf("L'ordinateur joue en position %d\n", position);
            }
        }
        
        // Vérification VICTOIRE JOUEUR
        if ((plateau[0] == 'X' && plateau[1] == 'X' && plateau[2] == 'X') ||
            (plateau[3] == 'X' && plateau[4] == 'X' && plateau[5] == 'X') ||
            (plateau[6] == 'X' && plateau[7] == 'X' && plateau[8] == 'X') ||
            (plateau[0] == 'X' && plateau[3] == 'X' && plateau[6] == 'X') ||
            (plateau[1] == 'X' && plateau[4] == 'X' && plateau[7] == 'X') ||
            (plateau[2] == 'X' && plateau[5] == 'X' && plateau[8] == 'X') ||
            (plateau[0] == 'X' && plateau[4] == 'X' && plateau[8] == 'X') ||
            (plateau[2] == 'X' && plateau[4] == 'X' && plateau[6] == 'X')) {
            
            system("clear");
            printf("\n⭐️⭐️⭐️ FELICITATIONS! ⭐️⭐️⭐️\n");
            printf("       VOUS AVEZ GAGNE!\n");
            break;
        }
        
        // Vérification VICTOIRE ORDINATEUR
        if ((plateau[0] == 'O' && plateau[1] == 'O' && plateau[2] == 'O') ||
            (plateau[3] == 'O' && plateau[4] == 'O' && plateau[5] == 'O') ||
            (plateau[6] == 'O' && plateau[7] == 'O' && plateau[8] == 'O') ||
            (plateau[0] == 'O' && plateau[3] == 'O' && plateau[6] == 'O') ||
            (plateau[1] == 'O' && plateau[4] == 'O' && plateau[7] == 'O') ||
            (plateau[2] == 'O' && plateau[5] == 'O' && plateau[8] == 'O') ||
            (plateau[0] == 'O' && plateau[4] == 'O' && plateau[8] == 'O') ||
            (plateau[2] == 'O' && plateau[4] == 'O' && plateau[6] == 'O')) {
            
            system("clear");
            printf("\n💻💻💻 ORDINATEUR GAGNE! 💻💻💻\n");
            printf("     L'IA a battu l'humain!\n");
            break;
        }
        
        // Vérification MATCH NUL
        int plein = 1;
        for (i = 0; i < 9; i++) {
            if (plateau[i] == ' ') {
                plein = 0;
                break;
            }
        }
        if (plein) {
            system("clear");
            printf("\n🤝🤝🤝 MATCH NUL! 🤝🤝🤝\n");
            printf("   Aucun gagnant cette fois!\n");
            break;
        }
        
        // Changer de tour
        tour = !tour;
    }
    
    // Affichage final du plateau
    printf("Plateau final:\n\n");
    printf(" %c | %c | %c \n", plateau[0], plateau[1], plateau[2]);
    printf("-----------\n");
    printf(" %c | %c | %c \n", plateau[3], plateau[4], plateau[5]);
    printf("-----------\n");
    printf(" %c | %c | %c \n", plateau[6], plateau[7], plateau[8]);
    printf("\n");
    printf("Merci d'avoir joué! 🎮\n");
}