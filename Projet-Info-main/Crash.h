#ifndef crash_h
#define crash_h

#include "bibli.h"

typedef struct Victime{
    int age;
    int genre;
    int gravite;
    int type;
    struct Victime *suivant;
}Victime;

typedef struct Vehicule{
    Victime *car;
    int trajet;
    int id;
    struct Vehicule *suivant;
}Vehicule;

typedef struct AvlCrash{
    int hauteur;
    long long cle;// Colision_id + annees
    Vehicule *vehicule;
    struct AvlCrash *gauche;
    struct AvlCrash *droit;
}AvlCrash;

//Lit le fichier, construit l'AVL et lance le menu de recherche

void modeCrashData(const char *cheminCsv);
#endif
