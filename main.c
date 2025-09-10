#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define TAILLE_MAX 100

void mettreEnMinuscules(char *chaine) {
    for (int i = 0; chaine[i]; i++) {
        chaine[i] = tolower((unsigned char)chaine[i]);
    }
}

int reponseAleatoire(int nombreDeReponses) {
    return rand() % nombreDeReponses;  
}

void dialogueChatbot() {
    char saisieUtilisateur[TAILLE_MAX];

    char *motsClesPositifs[] = {"heureux", "super", "bien", "joyeux"};
    char *motsClesNegatifs[] = {"triste", "en colère", "abattu", "déçu"};
    char *motsClesNeutres[] = {"bonjour", "comment ça va", "aide"};

    char *reponsesPositives[] = {
        "C'est génial ! Garde cette énergie positive !",
        "Super ! Je suis tellement content de l'entendre !",
        "C'est top ! Continue à sourire !"
    };
    char *reponsesNegatives[] = {
        "Oh non ! J'espère que ça ira mieux bientôt.",
        "Désolé d'entendre ça. Si tu veux en parler, je suis là.",
        "J'espère que ta journée s'améliorera ! Prends soin de toi."
    };
    char *reponsesNeutres[] = {
        "Bonjour ! Comment puis-je t'aider aujourd'hui ?",
        "Salut ! Que puis-je faire pour toi ?",
        "Hé ! De quoi veux-tu parler ?"
    };

    char historiqueUtilisateur[MAX_MESSAGES][TAILLE_MAX];
    char historiqueBot[MAX_MESSAGES][TAILLE_MAX];
    int nombreMessages = 0;

    srand(time(NULL));  

    printf("BoOtchAt : Bonjour !\nPose-moi une question ou tape 'exit' pour quitter.\n");
    printf("Tape 'histo' pour afficher l'historique de la conversation.\n");

    while (1) {
        printf("Vous : ");
        fgets(saisieUtilisateur, sizeof(saisieUtilisateur), stdin);
        saisieUtilisateur[strcspn(saisieUtilisateur, "\n")] = 0;  
        mettreEnMinuscules(saisieUtilisateur);

        if (strcmp(saisieUtilisateur, "exit") == 0) {
            printf("BoOtchAt : Au revoir !\n");
            break;
        }

        if (strcmp(saisieUtilisateur, "histo") == 0) {
            printf("---- Historique de la conversation ----\n");
            if (nombreMessages == 0) {
                printf("Aucun message échangé pour le moment.\n");
            }
            for (int i = 0; i < nombreMessages; i++) {
                printf("Vous : %s\n", historiqueUtilisateur[i]);
                printf("BoOtchAt : %s\n", historiqueBot[i]);
            }
            continue;  
        }

        strncpy(historiqueUtilisateur[nombreMessages], saisieUtilisateur, TAILLE_MAX);
        historiqueUtilisateur[nombreMessages][TAILLE_MAX-1] = '\0';

        int sentiment = 0;  
        for (int i = 0; i < sizeof(motsClesPositifs) / sizeof(motsClesPositifs[0]); i++) {
            if (strstr(saisieUtilisateur, motsClesPositifs[i]) != NULL) {
                sentiment = 1;  
                break;
            }
        }

        if (sentiment == 0) {  
            for (int i = 0; i < sizeof(motsClesNegatifs) / sizeof(motsClesNegatifs[0]); i++) {
                if (strstr(saisieUtilisateur, motsClesNegatifs[i]) != NULL) {
                    sentiment = -1;  
                    break;
                }
            }
        }

        char reponseTemporaire[TAILLE_MAX];

        if (sentiment == 1) {
            strncpy(reponseTemporaire, reponsesPositives[reponseAleatoire(3)], TAILLE_MAX);
        } else if (sentiment == -1) {
            strncpy(reponseTemporaire, reponsesNegatives[reponseAleatoire(3)], TAILLE_MAX);
        } else {
            strncpy(reponseTemporaire, reponsesNeutres[reponseAleatoire(3)], TAILLE_MAX);
        }
        reponseTemporaire[TAILLE_MAX-1] = '\0';

        printf("BoOtchAt : %s\n", reponseTemporaire);

        strncpy(historiqueBot[nombreMessages], reponseTemporaire, TAILLE_MAX);
        historiqueBot[nombreMessages][TAILLE_MAX-1] = '\0';

        nombreMessages++;

        if (nombreMessages >= MAX_MESSAGES) {
            printf("BoOtchAt : L'historique est plein, il sera réinitialisé.\n");
            nombreMessages = 0;  
        }
    }
}

int main() {
    int choix;

    printf("\t\t --- Chatbot ---\n");

    while (1) {
        printf("1. Discuter avec BoOtchAt\n");
        printf("2. Quitter\n");
        printf("Entrez votre choix : ");
        scanf("%d", &choix);
        getchar(); 

        if (choix == 1) {
            dialogueChatbot();
        } else if (choix == 2) {
            printf("BoOtchAt : Au revoir !\n");
            break;
        } else {
            printf("Choix invalide, ressayez.\n");
        }
    }

    return 0;
}
