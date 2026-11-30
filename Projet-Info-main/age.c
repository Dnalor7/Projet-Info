
#include "bibli.h"
#include "csv.h"
#include "Age.h"
 

 
#define LARGEUR_BARRE 20
 
static const char *NOM_GENRE[2] = {"Hommes", "Femmes"};
static const char *NOM_TYPE[3]  = {"Conducteur", "Passager", "Pieton"};

 
static ChainonAge *chercherAge(ChainonnAge **tete, int age){  // renvoyer le chainon de l'age demande par l'utilisateur pour un tri par age croissant 
	
	ChainonAge *prec = NULL;
	ChainonAge *p = *tete;
	ChainonAge *nouveau;
	int g, t;
	
	
	while ( p != NULL && p->age < age){
	
		prec = p;
		p = p->suivant;
	}
	
	if ( p != NULL && p->age == age ){
	
		return p;
	}
	
	nouveau = malloc(sizeof(ChainonAge));
	
	if (nouveau == NULL) {exit(1);}
	
	for (g = 0; g < NB_GENRES; g++) {
        	for (t = 0; t < NB_TYPES; t++) {
            	nouveau->nb[g][t] = 0;
        	}
   	}
   	
   	nouveau->suivant = p;
   	
   	if ( prec == NULL){
   	
   	*tete = nouveau; // insertion au debut de la liste 
   	}
   	else{
   	
   	prec->suivant = nouveau;
   	}
   	return nouveau;}
   	
static void libererListe(ChainonAge *tete) {
    	
    	ChainonAge *suivant;
 
    	while (tete != NULL) {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}
   	
static int construireListe(FILE *f, ChainonAge **tete) {

    Ligne l;
    ChainonAge *c;
    int g, t;
    int ignores = 0;
 
    sauterEntete(f);
 
    while (lireLigne(f, &l) == 1) {
 
        // Age inconnu : on ne peut pas placer la personne dans la pyramide
        if (l.age < 0) {
            ignores++;jai pas compris la parti t
            
            continue;
        }
 
        // Genre : 0 homme, 1 femme, 2 non relevé (les deux cases à 0)
        if (l.genre[0] == 1)      g = 0;
        else if (l.genre[1] == 1) g = 1;
        else                      g = 2;
 
        // Type : 0 conducteur, 1 passager, 2 piéton
        t = 0;
        while (t < NB_TYPES - 1 && l.type[t] != 1) {
            t++;
        }
 
        c = chercherAge(tete, l.age);
        c->nb[g][t] = c->nb[g][t] + 1;
    }
    return ignores;
}
