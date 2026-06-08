#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct
{
    int Ndossier;
    char nom[50];
    char prenom[50];
    float note;
} Etudiant;

Etudiant tab[MAX];
int n = 0;

void ajouterEtudiant()
{
    if (n < MAX)
    {
        printf("Entrez le numéro de dossier: ");
        scanf("%d", &tab[n].Ndossier);
        printf("Entrez le nom: ");
        scanf("%s", tab[n].nom);
        printf("Entrez le prénom: ");
        scanf("%s", tab[n].prenom);
        printf("Entrez la note: ");
        scanf("%f", &tab[n].note);
        n++;
    }
    else
    {
        printf("Capacité maximale atteinte.\n");
    }
}