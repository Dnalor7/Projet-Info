# Project Crash Tech
Programme en C qui affiche des statistiques sur les accidents de la route survenus en France entre 2005 et 2024, à partir d'un fichier de données .csv (données de l'Observatoire National Interministériel de la Sécurité Routière).

Projet réalisé en Préing 2 à CY Tech par: DONFACK Endy; HOUHOU Hachem; NJIKE ROLAND.

Compilation:
Dans le dossier du Projet taper: Make
Cela crée un exécutable crashTech.

Dans le dossier du Projet taper: Make clean
cela supprime l'exécutable.

Taper: ./crashTech *Fichier*.csv
exemple: ./crashTech accidents.csv //pour exécuter le programme avec le petit fichier.
Le fichier doit avoir le même format que celui fourni : 9 colonnes séparées par des ; et une première ligne d'en-tête.

Exécution:
Au lancement choisir le mode de traitement souhaité ou quitter le programme.

1. ModeYearData:
  Entrez l'année entre 2005 et 2024 dont vous avoir les statistiques (Nombre d'accidents; Nombre d'individu pour chaque type de gavité)
2. ModeAgeData:
  Qui va demandé de choisir entre une pyramide des âge par genre ou une répartitio par type de personne.
    qui comprennent des statisques en fonction du type(conducteur, passagé, piéton, quelconque) et du genre(homme, femme, quelconque)
3. ModeCrashData:
  Entrez l'année recherché;
  Entrer le collision id.
  et cela créera une clé pour la recherche d'information et vous retourne les données d'un accident précis.


                Organisation du code
Fichier	               |             Rôle
main.c	               |            Menu de choix du mode
bibli.h	               |            Bibliothèques et constantes communes
csv.c / csv.h	         |            Lecture et vérification des lignes du fichier CSV
Year.c / year.h	       |            Mode YEAR_DATA (tableau statique, une case par année)
age.c / Age.h	         |            Mode AGE_DATA (liste chaînée, un chaînon par âge)
Crash.c / Crash.h	     |            Mode CRASH_DATA (AVL d'accidents → liste de véhicules → liste de victimes)
Makefile	             |            Compilation et nettoyage
