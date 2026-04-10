#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "getABBD.h"
#include "filtre.h"
#include <time.h>



int main()
{
    generateBDD("ressource/bdd_wordle.txt","ressource/bdd_wordle_clean.txt");

    char listeMots[TOTAL_WORDS][MAX_WORD_LENGTH];
    getWord("ressource/bdd_wordle_clean.txt", listeMots);

    srand(time(NULL));

    char restart = 'c';

    while(restart != 'q')
    {
        int choix;

        printf("\n===== MENU =====\n");
        printf("1. Jouer à Wordle\n");
        printf("2. Mode Filtre\n");
        printf("q. Quitter\n");
        printf("-----------------\n");
        printf(" Aide :\n");
        printf(" - Tapez 1 pour jouer au Wordle (6 essais max)\n");
        printf(" - Tapez 2 pour filtrer les mots (inclure/exclure/prefixe/sous-chaîne)\n");
        printf(" - Tapez q pour quitter le programme\n");
        printf("-----------------\n");
        printf("Choix: ");
        scanf("%d", &choix);

        // =========================
        //  MODE JEU
        // =========================
        if(choix == 1)
        {
            int randomIndex = rand() % TOTAL_WORDS;
            int is_victory = 0;

            char guess[6];
            int num_try = 0;

            while(num_try < 6)
            {
                num_try++;
                printf("Try number: %d\n", num_try);
                printf("Enter a 5-letter word: ");
                scanf("%s", guess);

                int valid = 0;
                while(!valid)
                {
                    if(checkValidWord(guess, listeMots))
                        valid = 1;
                    else
                    {
                        printf("Invalid word, try again: ");
                        scanf("%s", guess);
                    }
                }

                char try[] = "xxxxx";
                checkLetters(listeMots[randomIndex], guess, try);

                printf("--------------------------\n");
                displayColorLetter(guess, try);
                printf("--------------------------\n");

                if(!strcmp(try, "vvvvv"))
                {
                    is_victory = 1;
                    printf("You have won!\n");
                    break;
                }
            }

            if(is_victory)
                printf("Bravo! Found in %d tries\n", num_try);
            else
                printf("You lost! Word was: %s\n", listeMots[randomIndex]);
        }

        // =========================
        // 🔎 MODE FILTRE
        // =========================
       
	else if(choix == 2)
	{
	    char lettre[2];
	    printf("Entrez une lettre: ");
	    scanf("%s", lettre);

	    printf("\n--- RESULTATS ---\n");

	    int compteur = 0;
	    for(int i = 0; i < TOTAL_WORDS; i++)
	    {
		// Comparaison en majuscules
		if(strchr(listeMots[i], toupper(lettre[0])) != NULL)
		{
		    printf("%s\n", listeMots[i]);  // affiche chaque mot trouvé
		    compteur++;
		}
	    }

	    if (compteur == 0) {
		printf("Aucun mot trouvé avec cette lettre.\n");
	    } else {
		printf("\nTotal: %d mots trouvés.\n", compteur);
	    }
	}


        printf("\nRestart? (q to quit): ");
        scanf(" %c", &restart);
    }
    

    return 0;
}

