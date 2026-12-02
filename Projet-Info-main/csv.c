#include "bibli.h"
#include "csv.h"

#define NB_COLONNES 9
#define TAILLE_LIGNE 256

static int nbIgnorees = 0;      // lignes inutilisables sautées

// Convertit convertir une chaîne de caractères en nombre entier. Si le champ est vide, renvoie la valeur par défaut.
static int nombre(const char *champ, int defaut) {
    if (champ[0] == '\0') return defaut;
    return atoi(champ);
}

// Coupe la ligne à chaque ';' et range le début de chaque morceau dans champs[].
// Renvoie le nombre de morceaux trouvés.
static int decouper(char *ligne, char *champs[]) {
    int n = 0;
    char *p = ligne;

    while (n < NB_COLONNES) {
        champs[n] = p;
        n++;
        p = strchr(p, ';');      // cherche le prochain ';'
        if (p == NULL) break;    // plus de ';' : c'était le dernier morceau
        *p = '\0';               // remplace ';' par une fin de texte
        p++;                     // passe au morceau suivant
    }
    return n;
}

// Lit une ligne du fichier dans buf. Renvoie 0 à la fin du fichier.
// Ignore les lignes vides.
static int lireTexte(FILE *f, char *buf) {
    do {
        if (fgets(buf, TAILLE_LIGNE, f) == NULL) return 0; // Vérifie si la ligne récupérer est nul  
        buf[strcspn(buf, "\r\n")] = '\0'; // enlève le retour à la ligne (\r inclus, fichiers Windows)
    } while (buf[0] == '\0');
    return 1;
}

//Lit et ignore la première ligne du fichier si le fichier est vide sa affiche une erreur et sa quitte.
void sauterEntete(FILE *f) {
    char buf[TAILLE_LIGNE];
    if (fgets(buf, TAILLE_LIGNE, f) == NULL) {
        fprintf(stderr, "Erreur : fichier vide\n");
        exit(1);
    }
}

// Lit la prochaine ligne UTILISABLE du fichier et la range dans l.
// Renvoie 0 à la fin du fichier.
//  - Ligne inutilisable (colonnes manquantes, année hors 2005-2024,
//    identifiant invalide) : on la saute et on passe à la suivante.
//  - Valeur codée inconnue (type, gravité, genre, trajet) : on garde la
//    ligne, le champ est juste considéré comme "non renseigné".
int lireLigne(FILE *f, Ligne *l) {
    char buf[TAILLE_LIGNE];
    char *champs[NB_COLONNES];
    int type, gravite, genre, naiss;

    while (lireTexte(f, buf)) {

        // --- Ligne inutilisable : on la saute ---
        if (decouper(buf, champs) < NB_COLONNES) {
            nbIgnorees++;
            continue;
        }

        // On repart d'une structure vide : tous les tableaux sont à 0
        memset(l, 0, sizeof(Ligne));

        l->annee       = nombre(champs[0], 0);
        l->collisionId = nombre(champs[1], 0);
        l->vehiculeId  = nombre(champs[2], 0);

        if (l->annee < ANNEE_DEBUT || l->annee > ANNEE_FIN
            || l->collisionId < 1 || l->vehiculeId < 1) {
            nbIgnorees++;
            continue;
        }

        // --- Champs codés : valeur inconnue = "non renseigné" ---
        type    = nombre(champs[4], 0);
        gravite = nombre(champs[5], 0);
        genre   = nombre(champs[6], 0);
        naiss   = nombre(champs[7], 0);

        l->emplacement = nombre(champs[3], 0);

        l->trajet = nombre(champs[8], 0);
        if (l->trajet < 0) l->trajet = 0;              // -1 ou autre : non renseigné

        // Tableaux "interrupteurs" : on met 1 dans la bonne case.
        // Si la valeur est inconnue, toutes les cases restent à 0.
        if (type >= 1 && type <= 3)
            l->type[type - 1] = 1;
        if (gravite >= 1 && gravite <= 4)
            l->gravite[gravite - 1] = 1;
        if (genre == 1 || genre == 2)
            l->genre[genre - 1] = 1;

        // Âge = année de l'accident - année de naissance (-1 si inconnu)
        if (naiss > 1900 && naiss <= l->annee)
            l->age = l->annee - naiss;
        else
            l->age = -1;

        return 1;                                      // ligne trouvée
    }

    // Fin du fichier
    if (nbIgnorees > 0)
        printf("(%d lignes inutilisables ignorees dans le fichier)\n", nbIgnorees);
    return 0;
}
