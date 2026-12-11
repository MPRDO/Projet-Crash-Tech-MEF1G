                                             READ ME

notre projet est un outil d’analyses de données de differents accidents, s’etant deroulés entre 2005 et 2024,
il etudie differentes statistiques, selon plusieurs parametre, notamment l’age, le nombre de victimes et plusieurs autres qui seront detaillées dans le programme

----Fonctionnement du code :
 notre code va trier ces données d’accidents et permettre a l’utilisateur de choisir parmis 3 modes detaillés si dessous :

-year data : il s’agit d’un tableau qui reprend toute les années etudiées par les fichiers, et donne des informations importantes concernant le programme( combien d’accident, le nombre de blessés, la severité des blessures).

-age data : c’est une liste chainée represetant chaque age,et pour chaque age, il sera possible d’avoir des statistique sur ce dernier(ex :le genre)il pourra aussi choisir des filtres pour etayer sa recherche.

-crash data : il prend la forme d’un AVL et contiens tout les accidents du fichier, l’utilisateur devra entrer l’année et l’id de l’accident,et le programme lui donnera les details de l’accident que sont donnés dans le fichier .


----Comment utiliser le makefile :
Vous disposez de plusieurs fichiers et vous pouvez choisir entre 3 modes differents
Il faut d’abord compiler avec la commande make
Ensuite si vous choisissez :

-year data
Utilisez  : “  ./crashTech YEAR_DATA fichier.csv”

-age data
Utilisez :  “./crashTech AGE_DATA fichier.csv”

-crash data
Utilisez : “./crashTech CRASH_DATA fichier.csv”

Avec fichier.csv etant le fichier dont vous voulez utiliser les données

Pour supprimer l’executable et les fichiers.o
Utilisez la commande « make clean »

Et enfin pour quitter le programme entrez 0 dans le menu principal
