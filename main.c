#include <stdio.h>
#include <string.h>

void dialogueChatbot() {
    char input[100];

    printf("BoOtchAt:\t Bonjour!n Pose-moi une question ou tape 'exit' pour quitter.\n");

    while (1) {
        printf("Vous: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; 
        if (strcmp(input, "exit") == 0) {
            printf("BoOtchAt:\t Au revoir!\n");
            break;
        }
        else if (strstr(input, "comment ça va") != NULL) {
            printf("BoOtchAt: Je vais bien, merci!\n");
        }
        else if (strstr(input, "quel est ton nom") != NULL) {
            printf("BoOtchAt: Je suis BoOtchAt, votre assistant virtuel.\n");
        }
        else {
            printf("BoOtchAt: Desole, je n'ai pas compris.\n");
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
        }
        else if (choix == 2) {
            printf("BoOtchAt: Au revoir !\n");
            break;
        }
        else {
            printf("Choix invalide, reessayez.\n");
        }
    }

    return 0;
}
