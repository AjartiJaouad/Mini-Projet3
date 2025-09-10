#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>


int reponseAleatoire(int nombreDeReponses) {
    return rand() % nombreDeReponses;  
}

void dialogueChatbot() {
    char entree[100];

    
    char *motsClesPositifs[] = {"heureux", "super", "bien", "joyeux"};
    char *motsClesNegatifs[] = {"triste", "en colère", "abattu", "déçu"};
    char *motsClesNeutres[] = {"bonjour", "comment ça va", "aide"};

    char *reponsesPositives[] = {
        "C'est génial ! Garde cette énergie positive ! ",
        "Super ! Je suis tellement content de l'entendre ! ",
        "C'est top ! Continue à sourire ! "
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

    srand(time(NULL));  

    printf("BoOtchAt:\t Bonjour!\n Pose-moi une question ou tape 'exit' pour quitter.\n");

    while (1) {
        printf("Vous: ");
        fgets(entree, sizeof(entree), stdin);
        entree[strcspn(entree, "\n")] = 0;  

        if (strcmp(entree, "exit") == 0) {
            printf("BoOtchAt: Au revoir!\n");
            break;
        }

    
        int sentiment = 0;  
        for (int i = 0; i < sizeof(motsClesPositifs) / sizeof(motsClesPositifs[0]); i++) {
            if (strstr(entree, motsClesPositifs[i]) != NULL) {
                sentiment = 1;  
                break;
            }
        }

        if (sentiment == 0) {  
            for (int i = 0; i < sizeof(motsClesNegatifs) / sizeof(motsClesNegatifs[0]); i++) {
                if (strstr(entree, motsClesNegatifs[i]) != NULL) {
                    sentiment = -1;  
                    break;
                }
            }
        }

        if (sentiment == 1) {
            printf("BoOtchAt: %s\n", reponsesPositives[reponseAleatoire(3)]);
        } else if (sentiment == -1) {
            printf("BoOtchAt: %s\n", reponsesNegatives[reponseAleatoire(3)]);
        } else {
            printf("BoOtchAt: %s\n", reponsesNeutres[reponseAleatoire(3)]);
        }
    }
}

int main() {
    int choix;

    printf("\t\t ---Chatbot---\n");

    while (1) {
        printf("1. Discuter avec BoOtchAt\n");
        printf("2. Quitter\n");
        printf("Entrez votre choix: ");
        scanf("%d", &choix);
        getchar(); 

        if (choix == 1) {
            dialogueChatbot();
        } else if (choix == 2) {
            printf("BoOtchAt: Au revoir !\n");
            break;
        } else {
            printf("Choix invalide, reessayez.\n");
        }
    }

    return 0;
}
