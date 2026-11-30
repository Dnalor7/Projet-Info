#ifndef age_h
#define age_h
 
#include "bibli.h"
 
#define NB_GENRES 3   // 0 = homme, 1 = femme, 2 = genre non relevé
#define NB_TYPES  3   // 0 = conducteur, 1 = passager, 2 = piéton
 
// Un chaînon = un âge.
// nb[g][t] = nombre de personnes de cet âge, de genre g et de type t.
// Avec ce tableau croisé, on peut calculer n'importe quel filtre
// (ex : femmes piétonnes = nb[1][2]).
typedef struct ChainonAge{
    int age;
    int nb[NB_GENRES][NB_TYPES];
    struct ChainonAge *suivant;
}ChainonAge;
 
// Lit le fichier CSV, construit la liste chaînée puis lance le menu
void modeAgeData(const char *cheminCsv);
 
#endif

