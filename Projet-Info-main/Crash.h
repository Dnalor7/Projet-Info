#ifndef crash_h
#define crash_h

#include "bibli.h"

// Une victime (un chaînon = une ligne du CSV)
// Types "petits" pour limiter la mémoire : les codes tiennent dans un char.
typedef struct Victime{
    short age;          // -1 si inconnu
    char genre;         // 1 masculin, 2 féminin, 0 non relevé
    char gravite;       // 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger
    char type;          // 1 conducteur, 2 passager, 3 piéton
    struct Victime *suivant;
}Victime;

// Un véhicule impliqué dans l'accident
typedef struct Vehicule{
    int id;             // vehicule_id
    char trajet;        // purpose
    Victime *victimes;  // liste chaînée des victimes de ce véhicule
    struct Vehicule *suivant;
}Vehicule;

// Un nœud de l'AVL = un accident
typedef struct AvlCrash{
    long long cle;      // année * 100000000 + collision_id  (ex : 200500000001)
    int hauteur;
    Vehicule *vehicules;  // liste chaînée des véhicules de l'accident
    struct AvlCrash *gauche;
    struct AvlCrash *droit;
}AvlCrash;

// Lit le fichier CSV, construit l'AVL puis lance le menu de recherche
void modeCrashData(const char *cheminCsv);

#endif
