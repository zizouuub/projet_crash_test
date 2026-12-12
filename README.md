🚑 Crash Tech — Analyse des accidents de la route en France (2005–2024)

Programme en C conçu pour filtrer, stocker et analyser des données réelles d'accidents de la route survenus en France entre 2005 et 2024 (données issues de l'Observatoire National de la Sécurité Routière, au format CSV séparé par des points-virgules ;).

🎯 Description du projet

Le fichier CSV fourni regroupe les informations détaillées d'accidents (chaque ligne correspondant à une victime avec son année, l'identifiant de collision, le véhicule, la localisation/type d'usager, la gravité, le genre, l'année de naissance et le motif de trajet).

Le programme attend obligatoirement deux arguments en ligne de commande : le mode de traitement et le fichier de données. Trois modes sont prévus :

YEAR_DATA : statistiques par année de 2005 à 2024 (nombre d'accidents distincts et répartition des victimes par gravité : 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger), stockées dans un tableau statique de 20 cases et consultables via un menu interactif.

AGE_DATA : statistiques par âge des personnes impliquées (type d'usager, genre, filtres et visualisation en pourcentages / pyramide des âges).

CRASH_DATA : recherche d'un accident précis par année et collision_id, via un arbre AVL contenant des listes chaînées de véhicules et de victimes.

🛠️ Compilation et Exécution

1. Compilation avec Makefile

Depuis la racine du projet sous Linux :

make


Pour nettoyer les fichiers objets et l'exécutable généré ( a lancé apres la din de l'execution du programme) :

make clean


2. Exécution

Lancez l'exécutable en précisant le mode et le fichier CSV :

./crashTech YEAR_DATA data.csv
./crashTech AGE_DATA data.csv
./crashTech CRASH_DATA data.csv


📖 Utilisation des modes

Mode YEAR_DATA

Exécutez ./crashTech YEAR_DATA data.csv.

Dans le menu interactif, saisissez une année comprise entre 2005 et 2024 pour afficher le nombre d'accidents distincts et le décompte des victimes par gravité.

Saisissez 0 (ou Ctrl+D) pour quitter proprement le mode YEAR_DATA.

Les années déjà consultées sont conservées en mémoire pendant l'exécution afin d'éviter de relire tout le fichier à chaque demande.

Mode AGE_DATA

Exécutez ./crashTech AGE_DATA data.csv.

Le fichier est chargé en mémoire dans une liste chaînée triée par âge croissant (âges valides de 0 à 120 ans), puis le menu interactif s'affiche :

1 : Pyramide des âges avec détail par type d'usager (Conducteur, Passager, Pieton).

2 : Pyramide des âges avec détail par genre (Homme, Femme, Autre).

3 : Pyramide avec filtres personnalisés : choisissez un type d'usager (0=tous, 1=conducteur, 2=passager, 3=pieton), un genre (0=tous, 1=masculin, 2=feminin, 3=autre) et le détail affiché (1=type d'usager, 2=genre).

0 : Quitte le mode AGE_DATA et libère la mémoire de la liste chaînée.

Les données sont chargées une seule fois au démarrage du mode pour permettre d'enchaîner plusieurs affichages et filtres rapidement.

Mode CRASH_DATA

Exécutez ./crashTech CRASH_DATA data.csv.

Le programme construit un arbre AVL indexé par clé year + collision_id (sur 13 chiffres, ex. 200500000001), où chaque accident regroupe une liste chaînée de véhicules (id, motif) et chaque véhicule possède une liste chaînée de victimes (age, genre, gravite, type).

À l'invite, saisissez une année entre 2005 et 2024, puis l'identifiant numérique de l'accident (collision_id) pour afficher le récapitulatif des véhicules et victimes (ou Accident introuvable. si absent).

Saisissez 0 pour l'année (ou fermez l'entrée avec Ctrl+D) pour quitter le mode CRASH_DATA et libérer l'ensemble de l'arbre et des listes.
