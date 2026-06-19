#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// ON DEFINIT D'ABORD LES STRUCTURES D'ENREGISTRMENT
typedef struct
{
    int jour;
    int mois;
    int annee;
} Date;

typedef struct Cours
{
    int idCours;
    char nomCours[50];
    int coefficient;
    float note;
    struct Cours *suivant;
} Cours;

typedef struct Paiement
{
    int idPaiement;
    float montant;
    Date datePaiement;
    char motif[100]; /* ex: "Inscription", "Mensualite", "Examen" */
    struct Paiement *suivant;
} Paiement;

typedef struct
{
    int Ndossier;
    char nom[50];
    char prenom[50];
    int age;
    Date dateNaissance;
    char filiere[50];
    int niveau;       /* 1=L1, 2=L2, 3=L3, etc. */
    float fraisTotal; /* montant total dÃ» */
    float fraisPaye;  /* montant dÃ©jÃ  payÃ© */
    Cours *listeCours;
    int nbCours;
    Paiement *listePaiements;
} Etudiant;

// APRES AVOIR DEFINI LES STRUCTURES, ON PASSE AUX FNCTIONS DE GESTION DES ETUDIANT, COURS, PAIEMENTS, ETC.

void libererPaiements(Etudiant *e)
{
    Paiement *p = e->listePaiements;
    while (p)
    {
        Paiement *tmp = p->suivant;
        free(p);
        p = tmp;
    }
    e->listePaiements = NULL;
}
void libererCours(Etudiant *e)
{
    Cours *c = e->listeCours;
    while (c)
    {
        Cours *tmp = c->suivant;
        free(c);
        c = tmp;
    }
    e->listeCours = NULL;
    e->nbCours = 0;
}

Etudiant tab[MAX];
int n = 0;
// ETUDIANTS
float calculerMoyenne(Etudiant *e)
{
    if (e->nbCours == 0)
        return 0.0;
    float sommeCoef = 0, sommeNotes = 0;
    Cours *c = e->listeCours;
    while (c != NULL)
    {
        sommeNotes += c->note * c->coefficient;
        sommeCoef += c->coefficient;
        c = c->suivant;
    }
    return (sommeCoef > 0) ? sommeNotes / sommeCoef : 0.0;
}

char *getMention(float moy)
{
    if (moy >= 16)
        return "Tres Bien";
    if (moy >= 14)
        return "Bien";
    if (moy >= 12)
        return "Assez Bien";
    if (moy >= 10)
        return "Passable";
    return "Insuffisant";
}

void afficherDate(Date d)
{
    printf("%02d/%02d/%04d", d.jour, d.mois, d.annee);
}

Date saisirDate()
{
    Date d;
    printf("  Jour   : ");
    scanf("%d", &d.jour);
    printf("  Mois   : ");
    scanf("%d", &d.mois);
    printf("  Annee  : ");
    scanf("%d", &d.annee);
    return d;
}

void ajouter()
{
    printf("\n\t\t      AJOUT ETUDIANT     \n\n");
    if (n >= MAX)
    {
        printf("Liste pleine !\n");
        return;
    }

    tab[n].listeCours = NULL;
    tab[n].nbCours = 0;
    tab[n].listePaiements = NULL;
    tab[n].fraisPaye = 0.0;

    printf("Numero de dossier : ");
    scanf("%d", &tab[n].Ndossier);
    printf("Nom               : ");
    scanf("%s", tab[n].nom);
    printf("Prenom            : ");
    scanf("%s", tab[n].prenom);
    printf("Age               : ");
    scanf("%d", &tab[n].age);
    printf("Filiere           : ");
    scanf("%s", tab[n].filiere);
    printf("Niveau (1=L1...)  : ");
    scanf("%d", &tab[n].niveau);
    printf("Frais de scolarite (FCFA) : ");
    scanf("%f", &tab[n].fraisTotal);
    printf("Date de naissance :\n");
    tab[n].dateNaissance = saisirDate();

    n++;
    printf("Etudiant ajoute avec succes.\n");
}

void afficher()
{
    int i;
    printf("\n\t\t ===== LISTE DES ETUDIANTS =====\n\n");
    if (n == 0)
    {
        printf("Aucun etudiant.\n");
        return;
    }

    printf("%-6s %-15s %-15s %-5s %-10s %-5s %-10s %-10s\n",
           "Doss.", "Nom", "Prenom", "Age", "Filiere", "Niv", "Moyenne", "Situation");
    printf("--------------------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
    {
        float moy = calculerMoyenne(&tab[i]);
        printf("%-6d %-15s %-15s %-5d %-10s %-5d %-10.2f %-10s\n",
               tab[i].Ndossier, tab[i].nom, tab[i].prenom,
               tab[i].age, tab[i].filiere, tab[i].niveau,
               moy, getMention(moy));
    }
}

int trouverIndex(int Ndossier)
{
    for (int i = 0; i < n; i++)
        if (tab[i].Ndossier == Ndossier)
            return i;
    return -1;
}

void rechercher()
{
    int Ndossier;
    printf("\n\t\t ===== RECHERCHE =====\n\n");
    printf("Numero de dossier : ");
    scanf("%d", &Ndossier);
    int idx = trouverIndex(Ndossier);
    if (idx == -1)
    {
        printf("Etudiant introuvable.\n");
        return;
    }

    Etudiant *e = &tab[idx];
    float moy = calculerMoyenne(e);
    printf("\n--- FICHE ETUDIANT ---\n");
    printf("Dossier   : %d\n", e->Ndossier);
    printf("Nom       : %s %s\n", e->prenom, e->nom);
    printf("Age       : %d ans\n", e->age);
    printf("Naissance : ");
    afficherDate(e->dateNaissance);
    printf("\n");
    printf("Filiere   : %s  (Niveau %d)\n", e->filiere, e->niveau);
    printf("Moyenne   : %.2f/20 -- %s\n", moy, getMention(moy));
}

void modifier()
{
    int Ndossier;
    printf("\n\t\t ===== MODIFICATION =====\n\n");
    printf("Numero de dossier : ");
    scanf("%d", &Ndossier);
    int idx = trouverIndex(Ndossier);
    if (idx == -1)
    {
        printf("Etudiant introuvable.\n");
        return;
    }

    Etudiant *e = &tab[idx];
    printf("Nouveau nom    : ");
    scanf("%s", e->nom);
    printf("Nouveau prenom : ");
    scanf("%s", e->prenom);
    printf("Nouvel age     : ");
    scanf("%d", &e->age);
    printf("Nouvelle filiere : ");
    scanf("%s", e->filiere);
    printf("Nouveau niveau : ");
    scanf("%d", &e->niveau);
    printf("Modification reussie.\n");
}

void supprimer()
{
    int Ndossier;
    printf("\n\t\t ===== SUPPRESSION =====\n\n");
    printf("Numero de dossier : ");
    scanf("%d", &Ndossier);
    int idx = trouverIndex(Ndossier);
    if (idx == -1)
    {
        printf("Etudiant introuvable.\n");
        return;
    }

    libererCours(&tab[idx]);
    libererPaiements(&tab[idx]);
    for (int j = idx; j < n - 1; j++)
        tab[j] = tab[j + 1];
    n--;
    printf("Etudiant supprime.\n");
}

// COURS

void ajouterCours(Etudiant *e)
{
    Cours *c = (Cours *)malloc(sizeof(Cours));
    if (!c)
    {
        printf("Memoire insuffisante.\n");
        return;
    }

    printf("  ID cours      : ");
    scanf("%d", &c->idCours);
    printf("  Nom cours     : ");
    scanf("%s", c->nomCours);
    printf("  Coefficient   : ");
    scanf("%d", &c->coefficient);
    printf("  Note (sur 20) : ");
    scanf("%f", &c->note);

    c->suivant = e->listeCours;
    e->listeCours = c;
    e->nbCours++;
    printf("  Cours ajoute avec succes.\n");
}

void afficherCours(Etudiant *e)
{
    if (e->nbCours == 0)
    {
        printf("  Aucun cours enregistre.\n");
        return;
    }
    Cours *c = e->listeCours;
    printf("  %-5s %-25s %-5s %-6s\n", "ID", "Matiere", "Coef", "Note");
    printf("  --------------------------------------------------\n");
    while (c)
    {
        printf("  %-5d %-25s %-5d %.2f\n", c->idCours, c->nomCours, c->coefficient, c->note);
        c = c->suivant;
    }
}
// PAIEMENTS

void ajouterPaiement(Etudiant *e)
{
    Paiement *p = (Paiement *)malloc(sizeof(Paiement));
    if (!p)
    {
        printf("Memoire insuffisante.\n");
        return;
    }

    printf("  ID paiement : ");
    scanf("%d", &p->idPaiement);
    printf("  Montant     : ");
    scanf("%f", &p->montant);
    printf("  Motif       : ");
    scanf("%s", p->motif);
    printf("  Date du paiement :\n");
    p->datePaiement = saisirDate();

    p->suivant = e->listePaiements;
    e->listePaiements = p;
    e->fraisPaye += p->montant;
    printf("  Paiement enregistre. Reste a payer : %.2f FCFA\n",
           e->fraisTotal - e->fraisPaye);
}

void afficherPaiements(Etudiant *e)
{
    printf("  Frais total : %.2f FCFA | Paye : %.2f FCFA | Reste : %.2f FCFA\n",
           e->fraisTotal, e->fraisPaye, e->fraisTotal - e->fraisPaye);
    if (!e->listePaiements)
    {
        printf("  Aucun paiement enregistre.\n");
        return;
    }
    Paiement *p = e->listePaiements;
    printf("  %-5s %-15s %-20s %-12s\n", "ID", "Montant(FCFA)", "Motif", "Date");
    printf("  ----------------------------------------------------------\n");
    while (p)
    {
        printf("  %-5d %-15.2f %-20s ", p->idPaiement, p->montant, p->motif);
        afficherDate(p->datePaiement);
        printf("\n");
        p = p->suivant;
    }
}

void afficherBulletin()
{
    int Ndossier;
    printf("\n\t\t ===== BULLETIN DE NOTES =====\n\n");
    printf("Numero de dossier : ");
    scanf("%d", &Ndossier);
    int idx = trouverIndex(Ndossier);
    if (idx == -1)
    {
        printf("Etudiant introuvable.\n");
        return;
    }

    Etudiant *e = &tab[idx];
    float moy = calculerMoyenne(e);

    printf("\n========================================\n");
    printf("  BULLETIN DE NOTES\n");
    printf("========================================\n");
    printf("  Etudiant : %s %s\n", e->prenom, e->nom);
    printf("  Dossier  : %d\n", e->Ndossier);
    printf("  Filiere  : %s  |  Niveau : L%d\n", e->filiere, e->niveau);
    printf("----------------------------------------\n");
    afficherCours(e);
    printf("----------------------------------------\n");
    printf("  Moyenne generale : %.2f/20\n", moy);
    printf("  Mention          : %s\n", getMention(moy));
    printf("  Decision         : %s\n", moy >= 10 ? "ADMIS" : "AJOURNE");
    printf("========================================\n");
}

/* ============================================================
   PAIEMENTS MENU
   ============================================================ */

void menuPaiements()
{
    int Ndossier, choix;
    printf("\n\t\t ===== GESTION PAIEMENTS =====\n\n");
    printf("Numero de dossier : ");
    scanf("%d", &Ndossier);
    int idx = trouverIndex(Ndossier);
    if (idx == -1)
    {
        printf("Etudiant introuvable.\n");
        return;
    }

    Etudiant *e = &tab[idx];
    printf("\n1. Enregistrer un paiement\n");
    printf("2. Voir historique des paiements\n");
    printf("Choix : ");
    scanf("%d", &choix);
    if (choix == 1)
        ajouterPaiement(e);
    else if (choix == 2)
        afficherPaiements(e);
}

/* ============================================================
   COURS MENU
   ============================================================ */

void menuCours()
{
    int Ndossier, choix;
    printf("\n\t\t ===== GESTION COURS =====\n\n");
    printf("Numero de dossier : ");
    scanf("%d", &Ndossier);
    int idx = trouverIndex(Ndossier);
    if (idx == -1)
    {
        printf("Etudiant introuvable.\n");
        return;
    }

    Etudiant *e = &tab[idx];
    printf("\n1. Ajouter un cours / note\n");
    printf("2. Voir les cours\n");
    printf("Choix : ");
    scanf("%d", &choix);
    if (choix == 1)
        ajouterCours(e);
    else if (choix == 2)
        afficherCours(e);
}

/* ============================================================
   STATISTIQUES
   ============================================================ */

void statistiques()
{
    if (n == 0)
    {
        printf("Aucun etudiant.\n");
        return;
    }
    float min = 20, max = 0, somme = 0;
    int admis = 0;
    printf("\n\t\t ===== STATISTIQUES =====\n\n");
    for (int i = 0; i < n; i++)
    {
        float moy = calculerMoyenne(&tab[i]);
        if (moy < min)
            min = moy;
        if (moy > max)
            max = moy;
        somme += moy;
        if (moy >= 10)
            admis++;
    }
    printf("Nombre d'etudiants : %d\n", n);
    printf("Moyenne minimale   : %.2f\n", min);
    printf("Moyenne maximale   : %.2f\n", max);
    printf("Moyenne generale   : %.2f\n", somme / n);
    printf("Taux de reussite   : %.1f%%\n", (float)admis / n * 100);

    /* Etudiants avec frais impayÃ©s */
    printf("\n--- Etudiants avec frais en attente ---\n");
    int trouveImpaye = 0;
    for (int i = 0; i < n; i++)
    {
        float reste = tab[i].fraisTotal - tab[i].fraisPaye;
        if (reste > 0)
        {
            printf("  %s %s -- Reste : %.2f FCFA\n",
                   tab[i].prenom, tab[i].nom, reste);
            trouveImpaye = 1;
        }
    }
    if (!trouveImpaye)
        printf("  Tous les etudiants sont a jour.\n");
}

/* ============================================================
   SAUVEGARDE / CHARGEMENT
   ============================================================ */

void sauvegarder()
{
    FILE *f = fopen("scolarite.txt", "w");
    if (!f)
    {
        printf("Erreur ouverture fichier.\n");
        return;
    }

    fprintf(f, "%d\n", n);
    for (int i = 0; i < n; i++)
    {
        Etudiant *e = &tab[i];
        fprintf(f, "%d|%s|%s|%d|%s|%d|%.2f|%.2f|%d|%d|%d\n",
                e->Ndossier, e->nom, e->prenom, e->age,
                e->filiere, e->niveau, e->fraisTotal, e->fraisPaye,
                e->dateNaissance.jour, e->dateNaissance.mois, e->dateNaissance.annee);
        /* Cours */
        fprintf(f, "%d\n", e->nbCours);
        Cours *c = e->listeCours;
        while (c)
        {
            fprintf(f, "%d|%s|%d|%.2f\n", c->idCours, c->nomCours, c->coefficient, c->note);
            c = c->suivant;
        }
    }
    fclose(f);
    printf("Donnees sauvegardees dans scolarite.txt\n");
}

void charger()
{
    FILE *f = fopen("scolarite.txt", "r");
    if (!f)
        return;

    fscanf(f, "%d\n", &n);
    for (int i = 0; i < n; i++)
    {
        Etudiant *e = &tab[i];
        e->listeCours = NULL;
        e->nbCours = 0;
        e->listePaiements = NULL;

        fscanf(f, "%d|%49[^|]|%49[^|]|%d|%49[^|]|%d|%f|%f|%d|%d|%d\n",
               &e->Ndossier, e->nom, e->prenom, &e->age,
               e->filiere, &e->niveau, &e->fraisTotal, &e->fraisPaye,
               &e->dateNaissance.jour, &e->dateNaissance.mois, &e->dateNaissance.annee);

        int nbC;
        fscanf(f, "%d\n", &nbC);
        for (int j = 0; j < nbC; j++)
        {
            Cours *c = (Cours *)malloc(sizeof(Cours));
            fscanf(f, "%d|%49[^|]|%d|%f\n", &c->idCours, c->nomCours, &c->coefficient, &c->note);
            c->suivant = e->listeCours;
            e->listeCours = c;
            e->nbCours++;
        }
    }
    fclose(f);
    printf("Donnees chargees (%d etudiants).\n", n);
}

int main()
{
    int choix;
    charger();

    do
    {
        printf("\n\t\t============================================\n");
        printf("\t\t   SYSTEME DE GESTION DES SCOLARITES\n");
        printf("\t\t============================================\n");
        printf("\t\t 1. Ajouter un etudiant\n");
        printf("\t\t 2. Afficher tous les etudiants\n");
        printf("\t\t 3. Rechercher un etudiant\n");
        printf("\t\t 4. Modifier un etudiant\n");
        printf("\t\t 5. Supprimer un etudiant\n");
        printf("\t\t 6. Gerer les cours / notes\n");
        printf("\t\t 7. Afficher le bulletin\n");
        printf("\t\t 8. Gerer les paiements\n");
        printf("\t\t 9. Statistiques\n");
        printf("\t\t 10. Sauvegarder\n");
        printf("\t\t 0. Quitter\n");
        printf("\t\t--------------------------------------------\n");
        printf("Choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
            ajouter();
            break;
        case 2:
            afficher();
            break;
        case 3:
            rechercher();
            break;
        case 4:
            modifier();
            break;
        case 5:
            supprimer();
            break;
        case 6:
            menuCours();
            break;
        case 7:
            afficherBulletin();
            break;
        case 8:
            menuPaiements();
            break;
        case 9:
            statistiques();
            break;
        case 10:
            sauvegarder();
            break;
        case 0:
            sauvegarder();
            printf("Au revoir.\n");
            break;
        default:
            printf("Choix invalide.\n");
        }
    } while (choix != 0);

    /* Liberer la memoire */
    for (int i = 0; i < n; i++)
    {
        libererCours(&tab[i]);
        libererPaiements(&tab[i]);
    }

    return 0;
}