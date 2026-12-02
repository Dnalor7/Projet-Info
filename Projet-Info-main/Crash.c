#include "bibli.h"
#include "csv.h"
#include "Crash.h"


// =====================================================================
//  Outils
// =====================================================================

// Arrête le programme si une allocation a échoué
static void *allouer(size_t taille) {
    void *p = malloc(taille);
    if (p == NULL) {
        fprintf(stderr, "Erreur : plus assez de memoire\n");
        exit(1);
    }
    return p;
}

// Construit la clé d'un accident : 2005 et 1 donnent 200500000001
static long long fabriquerCle(int annee, int collisionId) {
    return (long long)annee * 100000000LL + collisionId;
}

// Les tableaux "interrupteurs" de Ligne ont un 1 dans la bonne case.
// Cette fonction retrouve le code d'origine (case 0 -> code 1, etc.).
// Renvoie 0 si aucune case n'est à 1.
static char retrouverCode(const int tab[], int taille) {
    int i;
    for (i = 0; i < taille; i++) {
        if (tab[i] == 1) return (char)(i + 1);
    }
    return 0;
}


// =====================================================================
//  AVL : hauteur et rotations
// =====================================================================

static int hauteur(AvlCrash *a) {
    if (a == NULL) return 0;
    return a->hauteur;
}

static int max(int x, int y) {
    if (x > y) return x;
    return y;
}

static void majHauteur(AvlCrash *a) {
    a->hauteur = 1 + max(hauteur(a->gauche), hauteur(a->droit));
}

static AvlCrash *rotationDroite(AvlCrash *a) {
    AvlCrash *b = a->gauche;
    a->gauche = b->droit;
    b->droit = a;
    majHauteur(a);
    majHauteur(b);
    return b;
}

static AvlCrash *rotationGauche(AvlCrash *a) {
    AvlCrash *b = a->droit;
    a->droit = b->gauche;
    b->gauche = a;
    majHauteur(a);
    majHauteur(b);
    return b;
}

// Remet l'arbre a en équilibre et renvoie sa nouvelle racine
static AvlCrash *equilibrer(AvlCrash *a) {
    int eq;

    majHauteur(a);
    eq = hauteur(a->gauche) - hauteur(a->droit);

    if (eq > 1) {                                        // trop lourd à gauche
        if (hauteur(a->gauche->gauche) < hauteur(a->gauche->droit))
            a->gauche = rotationGauche(a->gauche);       // cas gauche-droite
        return rotationDroite(a);
    }
    if (eq < -1) {                                       // trop lourd à droite
        if (hauteur(a->droit->droit) < hauteur(a->droit->gauche))
            a->droit = rotationDroite(a->droit);         // cas droite-gauche
        return rotationGauche(a);
    }
    return a;
}


// =====================================================================
//  Construction de l'arbre
// =====================================================================

static AvlCrash *creerNoeud(long long cle) {
    AvlCrash *n = allouer(sizeof(AvlCrash));
    if(n == NULL){
        exit(2);
    }
    n->cle = cle;
    n->hauteur = 1;
    n->vehicules = NULL;
    n->gauche = NULL;
    n->droit = NULL;
    return n;
}

// Cherche l'accident "cle" dans l'arbre et le crée s'il n'existe pas.
// Renvoie la nouvelle racine (l'arbre a pu tourner).
// *trouve reçoit l'adresse du nœud de l'accident (ancien ou nouveau).
static AvlCrash *insererAccident(AvlCrash *a, long long cle, AvlCrash **trouve) {
    if (a == NULL) {                    // CAS 1 : accident inconnu -> on le crée
        *trouve = creerNoeud(cle);
        return *trouve;
    }
    if (cle < a->cle)
        a->gauche = insererAccident(a->gauche, cle, trouve);
    else if (cle > a->cle)
        a->droit = insererAccident(a->droit, cle, trouve);
    else {                              // accident déjà présent
        *trouve = a;
        return a;
    }
    return equilibrer(a);
}

// Cherche le véhicule "id" dans la liste de l'accident.
// S'il n'existe pas, on l'ajoute à la fin (CAS 2).
static Vehicule *trouverVehicule(AvlCrash *accident, int id, int trajet) {
    Vehicule *v = accident->vehicules;
    Vehicule *dernier = NULL;

    while (v != NULL) {
        if (v->id == id) {              // véhicule déjà présent
            // Souvent seul le conducteur a un trajet renseigné (passagers à 0) :
            // si on n'avait pas encore de trajet, on prend celui-ci.
            if (v->trajet <= 0 && trajet > 0) v->trajet = (char)trajet;
            return v;
        }
        dernier = v;
        v = v->suivant;
    }

    v = allouer(sizeof(Vehicule));
    if(v == NULL){
        exit(3);
    }
    v->id = id;
    v->trajet = (char)trajet;           // purpose de la 1ère ligne lue pour ce véhicule
    v->victimes = NULL;
    v->suivant = NULL;

    if (dernier == NULL) accident->vehicules = v;
    else dernier->suivant = v;
    return v;
}

// Ajoute une victime à la fin de la liste du véhicule (CAS 3)
static void ajouterVictime(Vehicule *v, const Ligne *l) {
    Victime *n = allouer(sizeof(Victime));
    Victime *p;

    if(n == NULL){
        exit(4);
    }
    n->age     = (short)l->age;
    n->genre   = retrouverCode(l->genre, 2);
    n->gravite = retrouverCode(l->gravite, 4);
    n->type    = retrouverCode(l->type, 3);
    n->suivant = NULL;

    if (v->victimes == NULL) {
        v->victimes = n;
    } else {
        p = v->victimes;
        while (p->suivant != NULL) p = p->suivant;
        p->suivant = n;
    }
}

// Lit tout le fichier et construit l'arbre
static AvlCrash *construireArbre(FILE *f) {
    AvlCrash *racine = NULL;
    AvlCrash *accident;
    Vehicule *v;
    Ligne l;

    sauterEntete(f);

    while (lireLigne(f, &l) == 1) {
        // 1) trouver (ou créer) l'accident
        racine = insererAccident(racine, fabriquerCle(l.annee, l.collisionId), &accident);
        // 2) trouver (ou créer) le véhicule dans cet accident
        v = trouverVehicule(accident, l.vehiculeId, l.trajet);
        // 3) ajouter la victime dans ce véhicule
        ajouterVictime(v, &l);
    }
    return racine;
}


// =====================================================================
//  Recherche et affichage
// =====================================================================

static AvlCrash *rechercher(AvlCrash *a, long long cle) {
    while (a != NULL && a->cle != cle) {
        if (cle < a->cle) a = a->gauche;
        else a = a->droit;
    }
    return a;
}

static const char *texteTrajet(int t) {
    switch (t) {
        case 1: return "Domicile - travail";
        case 2: return "Domicile - ecole";
        case 3: return "Courses";
        case 4: return "Deplacement professionnel";
        case 5: return "Loisirs";
        case -1:
        case 0: return "Non renseigne";
        default: return "Autre";
    }
}

static const char *texteGravite(int g) {
    switch (g) {
        case 1: return "Indemne";
        case 2: return "Tue";
        case 3: return "Blesse grave";
        case 4: return "Blesse leger";
        default: return "Inconnu";
    }
}

static const char *texteGenre(int g) {
    switch (g) {
        case 1: return "Homme";
        case 2: return "Femme";
        default: return "Non releve";
    }
}

static const char *texteType(int t) {
    switch (t) {
        case 1: return "Conducteur";
        case 2: return "Passager";
        case 3: return "Pieton";
        default: return "Inconnu";
    }
}

static void afficherAccident(AvlCrash *a, int annee, int collisionId) {
    Vehicule *v;
    Victime *p;
    int numVeh = 0;

    printf("\n===== Accident %d / %08d =====\n", annee, collisionId);

    for (v = a->vehicules; v != NULL; v = v->suivant) {
        numVeh++;
        printf("\nVehicule %d (id %d) - trajet : %s\n", numVeh, v->id, texteTrajet(v->trajet));

        for (p = v->victimes; p != NULL; p = p->suivant) {
            printf("   - %-10s | ", texteType(p->type));
            if (p->age >= 0) printf("%3d ans    | ", p->age);
            else             printf("age inconnu | ");
            printf("%-10s | %s\n", texteGenre(p->genre), texteGravite(p->gravite));
        }
    }
}

// Lit un entier au clavier. Renvoie 1 si la saisie est correcte, 0 sinon.
static int lireEntier(const char *question, int *valeur) {
    char buf[64];
    printf("%s", question);
    if (fgets(buf, sizeof buf, stdin) == NULL) {   // fin de l'entrée (Ctrl+D)
        *valeur = 0;
        return 1;
    }
    return sscanf(buf, "%d", valeur) == 1;
}

static void menu(AvlCrash *racine) {
    int annee = -1, id;
    AvlCrash *a;

    while (annee != 0) {
        if (!lireEntier("\nAnnee de l'accident (0 pour quitter) : ", &annee)) {
            printf("Saisie invalide.\n");
            annee = -1;
            continue;
        }
        if (annee == 0) break;
        if (annee < ANNEE_DEBUT || annee > ANNEE_FIN) {
            printf("Annee hors de l'intervalle (%d a %d).\n", ANNEE_DEBUT, ANNEE_FIN);
            continue;
        }
        if (!lireEntier("Numero de l'accident (collision_id) : ", &id) || id < 1) {
            printf("Saisie invalide.\n");
            continue;
        }

        a = rechercher(racine, fabriquerCle(annee, id));
        if (a == NULL) printf("Aucun accident ne correspond a cette recherche.\n");
        else afficherAccident(a, annee, id);
    }
    printf("Au revoir.\n");
}


// =====================================================================
//  Libération de la mémoire
// =====================================================================

static void libererArbre(AvlCrash *a) {
    Vehicule *v, *vSuiv;
    Victime *p, *pSuiv;

    if (a == NULL) return;
    libererArbre(a->gauche);
    libererArbre(a->droit);

    v = a->vehicules;
    while (v != NULL) {
        p = v->victimes;
        while (p != NULL) {
            pSuiv = p->suivant;
            free(p);
            p = pSuiv;
        }
        vSuiv = v->suivant;
        free(v);
        v = vSuiv;
    }
    free(a);
}


// =====================================================================
//  Point d'entrée du mode CRASH_DATA
// =====================================================================

void modeCrashData(const char *cheminCsv) {
    FILE *f = fopen(cheminCsv, "r");
    AvlCrash *racine;

    if (f == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier %s\n", cheminCsv);
        exit(5);
    }

    racine = construireArbre(f);
    fclose(f);

    menu(racine);
    libererArbre(racine);
}
