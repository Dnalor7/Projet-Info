#include "bibli.h"
#include "csv.h"
#include "Age.h"
#define AUCUN          -1   // "pas de filtre"
#define VUE_GENRE       1   // colonnes = hommes / femmes
#define VUE_TYPE        2   // colonnes = conducteur / passager / pieton
#define LARGEUR_BARRE  12   // longueur maximale d'une barre de '#'
 
static const char *NOM_GENRE[2] = {"Hommes", "Femmes"};
static const char *NOM_TYPE[3]  = {"Conducteur", "Passager", "Pieton"};

static ChainonAge *creerChainon(int age) {
    ChainonAge *c = malloc(sizeof(ChainonAge));
    int g, t;
 
    if (c == NULL) {
        fprintf(stderr, "Erreur : plus de memoire\n");
        exit(1);
    }
    c->age = age;
    c->suivant = NULL;
    for (g = 0; g < NB_GENRES; g++) {
        for (t = 0; t < NB_TYPES; t++) {
            c->nb[g][t] = 0;
        }
    }
    return c;
}



static ChainonAge *chercherAge(ChainonAge **tete, int age){  // renvoyer le chainon de l'age demande par l'utilisateur pour un tri par age croissant 
	
	ChainonAge *prec = NULL;
	ChainonAge *p = *tete;
	ChainonAge *nouveau;


	while ( p != NULL && p->age < age){
	
		prec = p;
		p = p->suivant;
	}
	
	if ( p != NULL && p->age == age ){
	
		return p;
	}
	
	nouveau = creerChainon(age);   // cree le chainon : age rempli, compteurs a 0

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
            ignores++;
            
            continue;
        }

        // Type non renseigné (user_type = 0) : les trois cases sont à 0,
        // on ne sait pas dans quelle colonne la mettre -> on l'ignore
        if (l.type[0] == 0 && l.type[1] == 0 && l.type[2] == 0) {
            ignores++;
            continue;
        }

        // Genre : 0 homme, 1 femme, 2 non relevé (les deux cases à 0)
        if (l.genre[0] == 1)      g = 0;
        else if (l.genre[1] == 1) g = 1;
        else                      g = 2;
 
        // Type : 0 conducteur, 1 passager, 2 piéton
        // On est sûr qu'une case vaut 1 (le cas "aucune" est éliminé plus haut)
        t = 0;
        while (l.type[t] != 1) {
            t++;
        }
 
        c = chercherAge(tete, l.age);
        c->nb[g][t] = c->nb[g][t] + 1;
    }
    return ignores;
}
 	
  	
static int compter(ChainonAge *c, int genre, int type) { //permet de parcourir les lignes des tableau et eviter la ligne si la case n'est pas demandé 


    int g, t;
    int total = 0;
 
    for (g = 0; g < NB_GENRES; g++) {
        if (genre != -1 && genre != g) continue;
        for (t = 0; t < NB_TYPES; t++) {
            if (type != -1 && type != t) continue;
            total = total + c->nb[g][t];
        }
    }
    return total;
}   	
 
// fonction pour afficher le tableau en fonction des valeur de quelle element qu'on veut afficher 

static int valeurColonne(ChainonAge *c, int vue, int col, int filtreType, int filtreGenre) { 
    if (vue == VUE_GENRE) {
        if (filtreGenre != AUCUN && filtreGenre != col) return 0;
        return compter(c, col, filtreType);
    }
    if (filtreType != AUCUN && filtreType != col) return 0;
    return compter(c, filtreGenre, col);
}


static double pourcentage(int valeur, int total) {
    double resultat;
 
    if (total == 0) {
        return 0;                                  // evite la division par zero
    }
    // (double) transforme valeur en nombre a virgule AVANT la division.
    // Sans lui, 2 / 50 donnerait 0 (division entiere) au lieu de 0.04
    resultat = (double) valeur / total;            // la proportion : 0.04
    resultat = resultat * 100;                     // en pourcentage : 4.0
    return resultat;
}







static int longueurBarre(int valeur, int valeurMax) { 
    int n;
 
    if (valeurMax == 0) return 0;
    n = valeur * LARGEUR_BARRE / valeurMax;
    if (valeur > 0 && n == 0) n = 1;
    return n;
}

// versLaGauche = 1 : la barre est collee a droite (elle "pousse" vers la gauche).
static void dessinerBarre(int n, int versLaGauche) {
    int i;
 
    if (versLaGauche) {
        for (i = n; i < LARGEUR_BARRE; i++) putchar(' ');
    }
    for (i = 0; i < n; i++) putchar('#');
    if (!versLaGauche) {
        for (i = n; i < LARGEUR_BARRE; i++) putchar(' ');
    }
}
   
static void afficherPyramide(ChainonAge *tete, int vue, int filtreType, int filtreGenre) {
    ChainonAge *c;
    int nbCol = (vue == VUE_GENRE) ? 2 : 3;
    int v[3];                  // valeurs des colonnes pour un age
    int col, x, somme;
    int total = 0;             // nombre total de personnes affichees
    int vMax = 0;              // plus grande valeur (sert a regler les barres)
 
    // 1) Total et plus grande valeur : on parcourt toute la liste
    for (c = tete; c != NULL; c = c->suivant) {
        for (col = 0; col < nbCol; col++) {
            x = valeurColonne(c, vue, col, filtreType, filtreGenre);
            total = total + x;
            if (x > vMax) vMax = x;
        }
    }
    if (total == 0) {
        printf("\nAucune donnee pour ces filtres.\n");
        return;
    }
 
    // 2) En-tete
    printf("\n");
    if (vue == VUE_GENRE) {
        printf("%8s%19s | %s\n", "", NOM_GENRE[0], NOM_GENRE[1]);
    } else {
        printf("%8s", "");
        for (col = 0; col < 3; col++) {
            printf("| %-19s ", NOM_TYPE[col]);
        }
        printf("\n");
    }
 
    // 3) Une ligne par age
    for (c = tete; c != NULL; c = c->suivant) {
        somme = 0;
        for (col = 0; col < nbCol; col++) {
            v[col] = valeurColonne(c, vue, col, filtreType, filtreGenre);
            somme = somme + v[col];
        }
        if (somme == 0) continue;            // personne a cet age : on saute
 
        printf("%3d ans ", c->age);
 
        if (vue == VUE_GENRE) {
            // hommes a gauche, femmes a droite
            dessinerBarre(longueurBarre(v[0], vMax), 1);
            printf(" %5.1f%% | %5.1f%% ", pourcentage(v[0], total), pourcentage(v[1], total));
            dessinerBarre(longueurBarre(v[1], vMax), 0);
        } else {
            for (col = 0; col < 3; col++) {
                printf("| %5.1f%% ", pourcentage(v[col], total));
                dessinerBarre(longueurBarre(v[col], vMax), 0);
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("\nTotal affiche : %d personnes (100%% = ce total)\n", total);
}
   
static void viderClavier(void) { // vide le buffer pour pas entrer dans une boucle infinié
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}


static int demander(const char *question, int min, int max) {
    int choix;
    int resultat;
 
    while (1) {
        printf("%s", question);
        resultat = scanf("%d", &choix);
 
        if (resultat == EOF) {
            return 0;
        }
        if (resultat != 1) {
            printf("Saisie invalide.\n");
            viderClavier();
        }
        else if (choix < min || choix > max) {
            printf("Choix hors de l'intervalle (%d a %d).\n", min, max);
        }
        else {
            return choix;
        }
    }
}


static void menu(ChainonAge *tete) { // affichage intrface 
    int vue = -1;
    int filtreType, filtreGenre;
 
    while (vue != 0) {
        printf("\n===== AGE_DATA =====\n");
        printf("1 - Pyramide des ages par genre\n");
        printf("2 - Repartition par type de personne\n");
        printf("0 - Quitter\n");
        vue = demander("Choix : ", 0, 2);
 
        if (vue == 0) {
            printf("Au revoir.\n");
        }
        else {
            // On demande 0 pour "aucun filtre"; en interne, AUCUN vaut -1
            filtreType  = demander("Filtre type (0 aucun, 1 conducteur, 2 passager, 3 pieton) : ", 0, 3) - 1;
            filtreGenre = demander("Filtre genre (0 aucun, 1 homme, 2 femme) : ", 0, 2) - 1;
 
            afficherPyramide(tete, vue, filtreType, filtreGenre);
        }
    }
}

void modeAgeData(const char *cheminCsv) {
    FILE *f = fopen(cheminCsv, "r");
    ChainonAge *tete = NULL;
    int ignores;
 
    if (f == NULL) {
        printf("Impossible d'ouvrir le fichier %s\n", cheminCsv);
        exit(1);
    }
 
    ignores = construireListe(f, &tete);     // 1) on remplit la liste
    fclose(f);
 
    if (ignores > 0) {
        printf("(%d personnes ignorees : age ou type non renseigne)\n", ignores);
    }
 
    menu(tete);                              // 2) l'utilisateur consulte
    libererListe(tete);                      // 3) on nettoie
}
