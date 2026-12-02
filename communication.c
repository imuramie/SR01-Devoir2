#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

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
    char name[] = "valeur.txt";
    int nb = 42;

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        ecrire_fils(nb, name);
        printf("Fils : j'ai ecrit %d dans %s.\n", nb, name);

        return EXIT_SUCCESS;
    }

    int statut;

    if (waitpid(pid, &statut, 0) == -1) {
        perror("waitpid");
        return EXIT_FAILURE;
    }

    if (!WIFEXITED(statut) || WEXITSTATUS(statut) != EXIT_SUCCESS) {
        fprintf(stderr, "Erreur : le fils n'a pas termine correctement.\n");
        return EXIT_FAILURE;
    }

    int resultat;
    lire_pere(&resultat, name);

    printf("Pere : j'ai lu %d.\n", resultat);
    printf("Pere : le fichier %s a ete supprime.\n", name);

    return EXIT_SUCCESS;
}
