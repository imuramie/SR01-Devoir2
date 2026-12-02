#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
void ecrire_fils(int nb, char* name)
{
    FILE* fichier = fopen(name, "w");

    if (fichier == NULL) {
        perror("fopen ecriture");
        exit(EXIT_FAILURE);
    }

    if (fprintf(fichier, "%d\n", nb) < 0) {
        perror("fprintf");
        fclose(fichier);
        exit(EXIT_FAILURE);
    }

    if (fclose(fichier) == EOF) {
        perror("fclose ecriture");
        exit(EXIT_FAILURE);
    }
}

void lire_pere(int* nb, char* name)
{
    FILE* fichier = fopen(name, "r");

    if (fichier == NULL) {
        perror("fopen lecture");
        exit(EXIT_FAILURE);
    }

    if (fscanf(fichier, "%d", nb) != 1) {
        fprintf(stderr, "Erreur : entier absent ou invalide.\n");
        fclose(fichier);
        exit(EXIT_FAILURE);
    }

    if (fclose(fichier) == EOF) {
        perror("fclose lecture");
        exit(EXIT_FAILURE);
    }

    if (remove(name) != 0) {
        perror("remove");
        exit(EXIT_FAILURE);
    }
}


int main(void)
{
    char name1[] = "valeur1.txt";
    char name2[] = "valeur2.txt";
    int nb1 = 10;
    int nb2 = 20;

    sigset_t ensemble;


    sigemptyset(&ensemble);
    sigaddset(&ensemble, SIGUSR1);

    if (sigprocmask(SIG_BLOCK, &ensemble, NULL) == -1) {
        perror("sigprocmask");
        return EXIT_FAILURE;
    }


    pid_t fils1 = fork();

    if (fils1 == -1) {
        perror("fork fils1");
        return EXIT_FAILURE;
    }

    if (fils1 == 0) {
        int signal_recu;


        int erreur = sigwait(&ensemble, &signal_recu);

        if (erreur != 0) {
            fprintf(stderr, "sigwait : %s\n", strerror(erreur));
            return EXIT_FAILURE;
        }

        ecrire_fils(nb1, name1);
        printf("Fils 1 : j'ai ecrit %d dans %s.\n", nb1, name1);

        return EXIT_SUCCESS;
    }


    pid_t fils2 = fork();

    if (fils2 == -1) {
        perror("fork fils2");


        kill(fils1, SIGTERM);
        waitpid(fils1, NULL, 0);

        return EXIT_FAILURE;
    }

    if (fils2 == 0) {
        ecrire_fils(nb2, name2);
        printf("Fils 2 : j'ai ecrit %d dans %s.\n", nb2, name2);

        return EXIT_SUCCESS;
    }


    int statut2;

    if (waitpid(fils2, &statut2, 0) == -1) {
        perror("waitpid fils2");
        kill(fils1, SIGTERM);
        waitpid(fils1, NULL, 0);
        return EXIT_FAILURE;
    }

    if (!WIFEXITED(statut2)
        || WEXITSTATUS(statut2) != EXIT_SUCCESS) {
        fprintf(stderr, "Erreur : echec du fils 2.\n");
        kill(fils1, SIGTERM);
        waitpid(fils1, NULL, 0);
        return EXIT_FAILURE;
    }


    if (kill(fils1, SIGUSR1) == -1) {
        perror("kill SIGUSR1");
        kill(fils1, SIGTERM);
        waitpid(fils1, NULL, 0);
        return EXIT_FAILURE;
    }


    int statut1;

    if (waitpid(fils1, &statut1, 0) == -1) {
        perror("waitpid fils1");
        return EXIT_FAILURE;
    }

    if (!WIFEXITED(statut1)
        || WEXITSTATUS(statut1) != EXIT_SUCCESS) {
        fprintf(stderr, "Erreur : echec du fils 1.\n");
        return EXIT_FAILURE;
    }


    int resultat1;
    int resultat2;

    lire_pere(&resultat1, name1);
    lire_pere(&resultat2, name2);

    printf("Pere : nb1 = %d, nb2 = %d.\n", resultat1, resultat2);
    printf("Pere : les deux fichiers ont ete supprimes.\n");

    return EXIT_SUCCESS;
}
