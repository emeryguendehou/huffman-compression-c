# Compression de Huffman en C

Compresseur et décompresseur de fichiers texte sans perte, implémentant l'algorithme de codage de Huffman en C.

## Description

Ce programme réduit la taille d'un fichier texte en remplaçant chaque caractère par un code binaire de longueur variable : les caractères les plus fréquents reçoivent les codes les plus courts. L'opération est entièrement réversible, la décompression restituant le fichier d'origine à l'identique.

## Fonctionnalités

- Compression d'un fichier texte vers un fichier `.bin`.
- Décompression d'un fichier `.bin` vers un fichier reconstitué à l'identique.
- Construction de l'arbre de Huffman à partir des occurrences réelles des caractères du fichier.
- Sérialisation du dictionnaire de codes dans l'en-tête du fichier compressé, afin de rendre la décompression autonome.
- Gestion explicite de la mémoire (allocation, libération des arbres et du dictionnaire).
- Interface simple en ligne de commande.

## Fonctionnement

La chaîne de traitement suit les étapes classiques de l'algorithme de Huffman.

Compression :

1. Lecture du fichier et comptage des caractères distincts et de leurs occurrences.
2. Construction d'un noeud par caractère, regroupés dans une liste chaînée triée par occurrence croissante.
3. Fusion répétée des deux noeuds d'occurrence minimale jusqu'à obtenir un arbre binaire unique : l'arbre de Huffman.
4. Parcours de l'arbre pour générer le code binaire de chaque caractère (gauche = 0, droite = 1).
5. Écriture d'un en-tête décrivant le dictionnaire (caractères, codes et tailles), puis du corps codé.

Décompression :

1. Lecture de l'en-tête et reconstruction de l'arbre binaire.
2. Parcours de l'arbre guidé par la suite de bits lue, restituant chaque caractère.
3. Écriture du fichier reconstitué.

## Périmètre

Projet complet couvrant les deux sens, compression et décompression. Il cible des fichiers texte (caractères ASCII) et constitue une mise en oeuvre pédagogique de l'algorithme : l'objectif est la clarté de l'implémentation de l'arbre et du dictionnaire, sans optimisation du flux binaire (les bits du corps codé sont écrits sur un octet chacun).

## Installation

Prérequis : un compilateur C (par exemple `gcc`) et `make`.

```bash
git clone https://github.com/emeryguendehou/huffman-compression-c.git
cd huffman-compression-c
make
```

La compilation produit l'exécutable `huffman`.

## Utilisation

Lancer le programme :

```bash
./huffman
```

Le programme propose deux options :

- `1` pour compresser : saisir le nom du fichier à compresser. Le résultat est écrit dans `<nom>.bin`.
- `2` pour décompresser : saisir le nom du fichier `.bin`. Le résultat est écrit dans un fichier suffixé `_decompresse`.

Exemple avec le fichier fourni dans `examples/` :

```bash
./huffman          # choisir 1, puis saisir : examples/exemple.txt
./huffman          # choisir 2, puis saisir : examples/exemple.txt.bin
```

Le fichier `examples/exemple.txt_decompresse` doit alors être identique à `examples/exemple.txt`.

## Configuration

Aucune configuration ni variable d'environnement n'est requise. Le programme ne dépend d'aucun service externe.

## Structure du projet

```
huffman-compression-c/
├── src/
│   ├── main.c        Interface en ligne de commande
│   ├── huffman.c     Implémentation de l'algorithme
│   └── huffman.h     Déclarations des structures et fonctions
├── examples/
│   └── exemple.txt   Fichier texte d'exemple
├── Makefile
├── LICENSE
└── README.md
```

## Stack technique

- Langage : C (norme C11)
- Compilation : GNU Make, gcc
- Structures : arbre binaire, liste chaînée, dictionnaire de codes

## Licence

Distribué sous licence MIT. Voir le fichier [LICENSE](LICENSE).
