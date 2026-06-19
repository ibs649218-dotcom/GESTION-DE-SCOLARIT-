# Projet de Gestion de la Scolarité

## Description
Ce projet est une application de gestion de la scolarité développée en langage C. Il permet d'administrer les informations des étudiants à travers une interface en mode console.

L'application facilite la gestion des dossiers étudiants en offrant plusieurs fonctionnalités de manipulation, de recherche et de sauvegarde des données.

---

## Objectifs du projet
- Mettre en pratique les structures de données en langage C.
- Utiliser les listes chaînées et les fichiers.
- Développer une application de gestion complète et modulaire.
- Appliquer les notions d'algorithmique et de complexité.

---

## Fonctionnalités

### Gestion des étudiants
- Ajouter un étudiant
- Modifier les informations d'un étudiant
- Supprimer un étudiant
- Rechercher un étudiant
- Afficher la liste des étudiants

### Gestion des données
- Sauvegarder les données dans un fichier
- Charger les données au démarrage du programme

---

## Structures de données utilisées
- Structures (`struct`)
- Listes chaînées
- Fichiers texte ou binaires
- Fonctions modulaires

---

## Structure du projet

```
Projet-SD/
│
├── src/
│   ├── main.c
│   ├── etudiant.c
│   ├── etudiant.h
│   ├── fichier.c
│   └── fichier.h
│
├── data/
│   └── etudiants.txt
│
├── docs/
│   └── Rapport.pdf
│
└── README.md
```

---

## Compilation

Avec GCC :

```bash
gcc src/*.c -o scolarite
```

Ou :

```bash
gcc main.c etudiant.c fichier.c -o scolarite
```

---

## Exécution

### Sous Windows

```bash
scolarite.exe
```

### Sous Linux

```bash
./scolarite
```

---

## Exemple d'utilisation

1. Lancer le programme.
2. Choisir (2) pour ajouter un etudiant
3. Suivre les instructions
4. Modifier, rechercher ou supprimer un étudiant.
5. Afficher 

---

## Compétences mobilisées
- Manipulation des procédures et fonctions en C
- Manipulation des pointeurs
- Manipulation des Listes chainées
- Utilisation des TRI
- Gestion dynamique de la mémoire
- Analyse de la complexité algorithmique
- Creativité 

---

## Auteurs

Projet réalisé dans le cadre du module :

**Structures de Données**

Étudiants :
- Ibrahima Sarr
- Fatou Ndiaye

Année universitaire : 25-26