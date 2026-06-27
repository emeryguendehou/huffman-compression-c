// Compression et décompression de fichiers texte par codage de Huffman.
// Auteur : Emery Guendehou
// Projet réalisé en binôme dans un cadre universitaire.

#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

// Noeud d'un arbre binaire de Huffman : un caractère et son occurrence.
typedef struct arbre Arbre_t;
struct arbre {
    char caractere;
    unsigned int occurence;
    Arbre_t *fils_gauche, *fils_droit;
};

// Liste chaînée servant à relier et à trier l'ensemble des arbres construits.
typedef struct liste_arbres Larbre_t;
struct liste_arbres {
    Arbre_t *arbre;      // Arbre contenant un caractère ASCII du fichier et son occurrence.
    Larbre_t *suivant;   // Pointeur vers l'arbre suivant de la liste.
};

// Entrée du dictionnaire : un caractère, son code de Huffman et la taille de ce code.
typedef struct dictionnaire Dictionnaire_t;
struct dictionnaire {
    char caractere;
    unsigned int taille_code;
    int *code;
};

// Construction et destruction des arbres.
Arbre_t *creation_dun_arbre(char caractere, unsigned int occurence, Arbre_t *fils_gauche, Arbre_t *fils_droit);
Arbre_t *extraction_arbre__a_occurence_minimale(Larbre_t *mon_arbre);
Arbre_t *creation_de_larbre_de_huffman(int occurence[], char caracteres[], int nombre_de_caractere_ascii);
Arbre_t *creation_branche_caractere(int taille_code, int *code, char caractere, Arbre_t *mon_arbre);
Arbre_t *reconstitution_arbre_binaire(FILE *fichier);
void destruction_arbre(Arbre_t *mon_arbre);

// Génération et destruction du dictionnaire de codes.
Dictionnaire_t **taille_du_code_caractere(Arbre_t *mon_arbre, char caractere, int taille_code, int i, int code[], Dictionnaire_t **mon_dictionnaire);
Dictionnaire_t **generation_du_code_de_huffman(int nombre_de_caractere_ascii, Arbre_t *mon_arbre, char caracteres[], int occurence[]);
void suppression_dictionnaire(Dictionnaire_t **mon_dictionnaire, int nombre_de_caractere_ascii);

// Analyse du fichier source.
int est_present(char lettre, char *mon_tableau, int taille_tableau, int MODE);
int nombre_caracteres_ascii(FILE *fichier);
void stockage_des_caracteres(FILE *fichier, int nombre_de_caractere_ascii, char caracteres[]);
void occurence_des_caracteres(FILE *fichier, char caracteres[], int nombre_de_caractere_ascii, int occurence[]);

// Gestion de la liste chaînée d'arbres.
Larbre_t *ajout_arbre_a_la_liste(Larbre_t *mon_arbre, int occurence, char caractere, Arbre_t *fils_gauche, Arbre_t *fils_droit);
Larbre_t *construction_dun_tas_darbres(Larbre_t *mon_arbre, int occurence[], char caracteres[], int nombre_de_caractere_ascii);
Larbre_t *suppression_arbre_binaire(Larbre_t *mon_arbre);
void classement_arbres_par_valeures_croissantes(Larbre_t *mon_arbre);

// Compression et décompression.
void compression_fichier(Dictionnaire_t **mon_dictionnaire, FILE *fichier_normal, FILE *fichier_compresse, int nombre_de_caractere_ascii);
void ecriture_caractere_decompresse(FILE *fichier, int *code_recupere, int taille_code, Arbre_t *mon_arbre);
void decompression_fichier(FILE *a_decompresser, FILE *decompression);

#endif // HUFFMAN_H
