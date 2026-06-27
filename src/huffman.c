// Implémentation de l'algorithme de compression / décompression de Huffman.
// Auteur : Emery Guendehou
// Projet réalisé en binôme dans un cadre universitaire.

#include "huffman.h"

// Création d'un noeud d'arbre binaire associé à un caractère et à son occurrence.
Arbre_t *creation_dun_arbre(char caractere, unsigned int occurence, Arbre_t *fils_gauche, Arbre_t *fils_droit) {
    Arbre_t *nouvel_arbre = malloc(sizeof(Arbre_t)); // Allocation mémoire de l'arbre.

    if (nouvel_arbre == NULL) { // Vérification de l'allocation mémoire.
        printf("Echec de l'allocation\n");
        exit(EXIT_FAILURE);
    }
    nouvel_arbre->caractere = caractere;
    nouvel_arbre->occurence = occurence;
    nouvel_arbre->fils_gauche = fils_gauche;
    nouvel_arbre->fils_droit = fils_droit;
    return nouvel_arbre;
}

// Fonction récursive libérant l'espace mémoire attribué à l'arbre.
void destruction_arbre(Arbre_t *mon_arbre) {
    if (mon_arbre == NULL) return;
    destruction_arbre(mon_arbre->fils_gauche);
    destruction_arbre(mon_arbre->fils_droit);
    free(mon_arbre);
}

// Retourne la position du caractère (MODE == 1) ou 1 s'il est présent (MODE == 0), 0 sinon.
int est_present(char lettre, char *mon_tableau, int taille_tableau, int MODE) {
    for (int i = 0; i < taille_tableau; i++) {
        if (mon_tableau[i] == lettre) {
            return (MODE == 1) ? i : 1;
        }
    }
    return 0;
}

// Compte le nombre de caractères distincts (parmi les 256 caractères ASCII) présents dans le fichier.
int nombre_caracteres_ascii(FILE *fichier) {
    int lettre, i = 0;
    char ascii[256] = {0};
    while ((lettre = fgetc(fichier)) != EOF) {
        if (est_present(lettre, ascii, 256, 0)) continue;
        ascii[i] = lettre;
        i++;
    }
    return i;
}

// Stocke les caractères distincts présents dans le fichier.
void stockage_des_caracteres(FILE *fichier, int nombre_de_caractere_ascii, char caracteres[]) {
    int lettre, i = 0;
    while ((lettre = fgetc(fichier)) != EOF) {
        if (est_present(lettre, caracteres, nombre_de_caractere_ascii, 0)) continue;
        caracteres[i] = lettre;
        i++;
    }
}

// Compte le nombre d'occurrences de chaque caractère.
void occurence_des_caracteres(FILE *fichier, char caracteres[], int nombre_de_caractere_ascii, int occurence[]) {
    int lettre, position;
    while ((lettre = fgetc(fichier)) != EOF) {
        position = est_present(lettre, caracteres, nombre_de_caractere_ascii, 1);
        occurence[position]++;
    }
}

/* Classement des arbres binaires par occurrence croissante. */

// Tri par sélection de la liste chaînée d'arbres, par occurrence croissante.
void classement_arbres_par_valeures_croissantes(Larbre_t *mon_arbre) {
    Larbre_t *arbre_courant = NULL, *arbre_successeur = NULL, *arbre_temporaire = NULL;
    Arbre_t *fils_gauche = NULL, *fils_droit = NULL;
    int occurence_minimal = 0;
    char caractere_a_occurence_minimal = 0;

    for (arbre_courant = mon_arbre; arbre_courant != NULL; arbre_courant = arbre_courant->suivant) {
        // Enregistrement de l'arbre minimum courant.
        arbre_temporaire = arbre_courant;
        occurence_minimal = arbre_courant->arbre->occurence;
        caractere_a_occurence_minimal = arbre_courant->arbre->caractere;
        fils_gauche = arbre_courant->arbre->fils_gauche;
        fils_droit = arbre_courant->arbre->fils_droit;

        for (arbre_successeur = arbre_courant->suivant; arbre_successeur != NULL; arbre_successeur = arbre_successeur->suivant) {
            if (occurence_minimal > arbre_successeur->arbre->occurence) {
                // L'arbre à l'occurrence minimale est désormais "arbre_temporaire".
                arbre_temporaire = arbre_successeur;
                occurence_minimal = arbre_temporaire->arbre->occurence;
                caractere_a_occurence_minimal = arbre_temporaire->arbre->caractere;
                fils_gauche = arbre_temporaire->arbre->fils_gauche;
                fils_droit = arbre_temporaire->arbre->fils_droit;
            }
        }
        // Echange des données entre l'arbre courant et l'arbre minimal trouvé.
        arbre_temporaire->arbre->occurence = arbre_courant->arbre->occurence;
        arbre_temporaire->arbre->caractere = arbre_courant->arbre->caractere;
        arbre_temporaire->arbre->fils_gauche = arbre_courant->arbre->fils_gauche;
        arbre_temporaire->arbre->fils_droit = arbre_courant->arbre->fils_droit;

        arbre_courant->arbre->occurence = occurence_minimal;
        arbre_courant->arbre->caractere = caractere_a_occurence_minimal;
        arbre_courant->arbre->fils_gauche = fils_gauche;
        arbre_courant->arbre->fils_droit = fils_droit;
    }
}

// Ajoute un arbre en fin de liste chaînée.
Larbre_t *ajout_arbre_a_la_liste(Larbre_t *mon_arbre, int occurence, char caractere, Arbre_t *fils_gauche, Arbre_t *fils_droit) {
    Larbre_t *nouvel_arbre = malloc(sizeof(Larbre_t));
    if (nouvel_arbre == NULL) {
        printf("Echec de l'allocation\n");
        exit(EXIT_FAILURE);
    }
    nouvel_arbre->arbre = creation_dun_arbre(caractere, occurence, fils_gauche, fils_droit);
    nouvel_arbre->suivant = NULL;

    // Si la liste est vide, le nouvel élément en devient la tête.
    if (mon_arbre == NULL) return nouvel_arbre;

    Larbre_t *arbre_temporaire = mon_arbre;
    // Recherche du dernier élément de la liste.
    while (arbre_temporaire->suivant != NULL) arbre_temporaire = arbre_temporaire->suivant;
    // Rattachement du nouvel arbre.
    arbre_temporaire->suivant = nouvel_arbre;
    return mon_arbre;
}

// Construit le tas d'arbres (un noeud par caractère ASCII) sous forme de liste chaînée.
Larbre_t *construction_dun_tas_darbres(Larbre_t *mon_arbre, int occurence[], char caracteres[], int nombre_de_caractere_ascii) {
    for (int i = 0; i < nombre_de_caractere_ascii; i++)
        mon_arbre = ajout_arbre_a_la_liste(mon_arbre, occurence[i], caracteres[i], NULL, NULL);
    return mon_arbre;
}

/* Retrait des deux arbres d'occurrence minimale, puis insertion d'un nouvel arbre
   dont la racine pointe sur les racines des deux arbres retirés. */

// Retire l'arbre de tête de la liste et retourne la nouvelle tête.
Larbre_t *suppression_arbre_binaire(Larbre_t *mon_arbre) {
    if (mon_arbre == NULL) return NULL;

    Larbre_t *nouvel_arbre = mon_arbre->suivant;
    free(mon_arbre); // Libération du maillon de liste retiré (l'arbre référencé reste vivant).
    return nouvel_arbre;
}

// Extrait l'arbre d'occurrence minimale (tête de liste, supposée triée).
Arbre_t *extraction_arbre__a_occurence_minimale(Larbre_t *mon_arbre) {
    if (mon_arbre == NULL) return NULL;
    return mon_arbre->arbre;
}

/* Répéter jusqu'à ce qu'il ne reste plus qu'un unique arbre binaire. */

// Construit l'arbre de Huffman complet en suivant les étapes de l'algorithme.
Arbre_t *creation_de_larbre_de_huffman(int occurence[], char caracteres[], int nombre_de_caractere_ascii) {
    Arbre_t *arbre_min_1 = NULL, *arbre_min_2 = NULL, *arbre_de_huffman = NULL;

    // Etape 1 : un noeud pour chaque caractère ASCII présent dans le fichier.
    Larbre_t *mon_arbre = NULL;
    mon_arbre = construction_dun_tas_darbres(mon_arbre, occurence, caracteres, nombre_de_caractere_ascii);

    Larbre_t *arbre_temporaire = mon_arbre;

    while (nombre_de_caractere_ascii) {
        // Etape 2 : classement des arbres par occurrence croissante.
        classement_arbres_par_valeures_croissantes(mon_arbre);
        // Etape 3 : extraction des deux arbres d'occurrence minimale.
        arbre_min_1 = extraction_arbre__a_occurence_minimale(arbre_temporaire);
        arbre_temporaire = suppression_arbre_binaire(arbre_temporaire);

        arbre_min_2 = extraction_arbre__a_occurence_minimale(arbre_temporaire);
        arbre_temporaire = suppression_arbre_binaire(arbre_temporaire);

        // Etape 4 : création d'un arbre regroupant les deux arbres minimaux.
        // '$' indique un noeud interne issu de la fusion de deux arbres.
        if (arbre_min_2 != NULL)
            arbre_de_huffman = creation_dun_arbre('$', arbre_min_1->occurence + arbre_min_2->occurence, arbre_min_1, arbre_min_2);
        else
            arbre_de_huffman = creation_dun_arbre('$', arbre_min_1->occurence, arbre_min_1, arbre_min_2);

        // Etape 5 : réinsertion du nouvel arbre dans la liste.
        arbre_temporaire = ajout_arbre_a_la_liste(arbre_temporaire, arbre_de_huffman->occurence, '$', arbre_de_huffman->fils_gauche, arbre_de_huffman->fils_droit);

        nombre_de_caractere_ascii--;
    }
    // Etape 6 : il ne reste plus qu'un arbre unique, retourné pour la suite de l'algorithme.
    return arbre_de_huffman;
}

/* Construction du dictionnaire des codes. */

// Parcourt l'arbre et enregistre, pour un caractère donné, son code et la taille de ce code.
Dictionnaire_t **taille_du_code_caractere(Arbre_t *mon_arbre, char caractere, int taille_code, int i, int code[], Dictionnaire_t **mon_dictionnaire) {
    if (mon_arbre->fils_gauche) {
        code[taille_code] = 0;
        taille_du_code_caractere(mon_arbre->fils_gauche, caractere, taille_code + 1, i, code, mon_dictionnaire);
    }
    if (mon_arbre->fils_droit) {
        code[taille_code] = 1;
        taille_du_code_caractere(mon_arbre->fils_droit, caractere, taille_code + 1, i, code, mon_dictionnaire);
    }
    if (!(mon_arbre->fils_gauche) && !(mon_arbre->fils_droit) && mon_arbre->caractere == caractere) {
        mon_dictionnaire[i] = malloc(sizeof(Dictionnaire_t));
        if (mon_dictionnaire[i] == NULL) {
            printf("Echec de l'allocation\n");
            exit(EXIT_FAILURE);
        }
        mon_dictionnaire[i]->caractere = caractere;
        mon_dictionnaire[i]->taille_code = taille_code - 1;
        mon_dictionnaire[i]->code = malloc(mon_dictionnaire[i]->taille_code * sizeof(int));
        for (int j = 1; j <= (int)mon_dictionnaire[i]->taille_code; j++)
            mon_dictionnaire[i]->code[j - 1] = code[j];
    }
    return mon_dictionnaire;
}

// Génère le dictionnaire complet des codes de Huffman du fichier.
Dictionnaire_t **generation_du_code_de_huffman(int nombre_de_caractere_ascii, Arbre_t *mon_arbre, char caracteres[], int occurence[]) {
    Dictionnaire_t **mon_dictionnaire = malloc(nombre_de_caractere_ascii * sizeof(Dictionnaire_t *));
    if (mon_dictionnaire == NULL) {
        printf("Echec de l'allocation\n");
        exit(EXIT_FAILURE);
    }
    int taille_code = 0, code[256] = {0};

    for (int i = 0; i < nombre_de_caractere_ascii; i++)
        mon_dictionnaire = taille_du_code_caractere(mon_arbre, caracteres[i], taille_code, i, code, mon_dictionnaire);
    return mon_dictionnaire;
}

// Libère le dictionnaire et l'ensemble de son contenu.
void suppression_dictionnaire(Dictionnaire_t **mon_dictionnaire, int nombre_de_caractere_ascii) {
    for (int i = 0; i < nombre_de_caractere_ascii; i++) {
        free(mon_dictionnaire[i]->code);
        free(mon_dictionnaire[i]);
    }
    free(mon_dictionnaire);
}

// Compresse le fichier : en-tête décrivant le dictionnaire, puis corps codé.
void compression_fichier(Dictionnaire_t **mon_dictionnaire, FILE *fichier_normal, FILE *fichier_compresse, int nombre_de_caractere_ascii) {
    int lettre = 0;
    // En-tête : nombre de caractères distincts.
    fwrite(&nombre_de_caractere_ascii, sizeof(char), 1, fichier_compresse);

    // En-tête : pour chaque caractère, sa taille de code, son code, puis le caractère.
    // Ces informations permettent de reconstruire l'arbre lors de la décompression.
    for (int i = 0; i < nombre_de_caractere_ascii; i++) {
        fwrite(&mon_dictionnaire[i]->taille_code, sizeof(char), 1, fichier_compresse);

        for (int j = 0; j < (int)mon_dictionnaire[i]->taille_code; j++)
            fwrite(&mon_dictionnaire[i]->code[j], sizeof(char), 1, fichier_compresse);

        fwrite(&mon_dictionnaire[i]->caractere, sizeof(char), 1, fichier_compresse);
    }

    // Corps : chaque caractère du fichier est remplacé par son code de Huffman.
    while ((lettre = fgetc(fichier_normal)) != EOF) {
        for (int i = 0; i < nombre_de_caractere_ascii; i++)
            if (mon_dictionnaire[i]->caractere == lettre)
                for (int j = 0; j < (int)mon_dictionnaire[i]->taille_code; j++)
                    fwrite(&mon_dictionnaire[i]->code[j], sizeof(char), 1, fichier_compresse);
    }
}

// Construit, dans l'arbre, la branche correspondant au code d'un caractère.
Arbre_t *creation_branche_caractere(int taille_code, int *code, char caractere, Arbre_t *mon_arbre) {
    Arbre_t *arbre_temporaire = mon_arbre;
    for (int i = 0; i < taille_code; i++) {
        if (code[i] == 0) {
            if (!arbre_temporaire->fils_gauche) arbre_temporaire->fils_gauche = creation_dun_arbre('$', 0, NULL, NULL);
            arbre_temporaire = arbre_temporaire->fils_gauche;
        } else if (code[i] == 1) {
            if (!arbre_temporaire->fils_droit) arbre_temporaire->fils_droit = creation_dun_arbre('$', 0, NULL, NULL);
            arbre_temporaire = arbre_temporaire->fils_droit;
        }
    }
    arbre_temporaire->caractere = caractere;
    return mon_arbre;
}

// Reconstruit l'arbre binaire à partir de l'en-tête du fichier compressé.
Arbre_t *reconstitution_arbre_binaire(FILE *fichier) {
    int nombre_de_caractere_ascii = 0, taille_code = 0;
    char caractere = 0;
    fread(&nombre_de_caractere_ascii, sizeof(char), 1, fichier); // Lecture du nombre de caractères ASCII.

    Arbre_t *mon_arbre = creation_dun_arbre('$', 0, NULL, NULL);

    for (int i = 0; i < nombre_de_caractere_ascii; i++) {
        fread(&taille_code, sizeof(char), 1, fichier);
        int *code = malloc(taille_code * sizeof(int));
        if (code == NULL) {
            printf("Echec de l'allocation\n");
            exit(EXIT_FAILURE);
        }
        for (int j = 0; j < taille_code; j++)
            fread((code + j), sizeof(char), 1, fichier);

        fread(&caractere, sizeof(char), 1, fichier);
        mon_arbre = creation_branche_caractere(taille_code, code, caractere, mon_arbre);
        free(code);
    }
    return mon_arbre;
}

// Décode la suite de bits et écrit chaque caractère reconstitué dans le fichier de sortie.
void ecriture_caractere_decompresse(FILE *fichier, int *code_recupere, int taille_code, Arbre_t *mon_arbre) {
    Arbre_t *arbre_temporaire = mon_arbre;
    int position = 0;
    for (int i = position; i < taille_code - 1; i++) {
        if (code_recupere[i] == 0) { arbre_temporaire = arbre_temporaire->fils_gauche; position++; }
        if (code_recupere[i] == 1) { arbre_temporaire = arbre_temporaire->fils_droit; position++; }
        if (!arbre_temporaire->fils_gauche && !arbre_temporaire->fils_droit) {
            fwrite(&arbre_temporaire->caractere, sizeof(char), 1, fichier);
            position = taille_code - position;
            arbre_temporaire = mon_arbre;
        }
    }
}

// Décompresse le fichier : reconstruction de l'arbre, lecture des bits, puis écriture du résultat.
void decompression_fichier(FILE *a_decompresser, FILE *decompression) {
    int octet = 0, taille_code = 1, *code_recupere = malloc(sizeof(int));
    if (code_recupere == NULL) {
        printf("Echec de l'allocation\n");
        exit(EXIT_FAILURE);
    }

    // Reconstruction de l'arbre binaire à partir de l'en-tête.
    Arbre_t *mon_arbre = reconstitution_arbre_binaire(a_decompresser);

    while (fread(&octet, sizeof(char), 1, a_decompresser) != 0) { // Lecture du corps codé.
        code_recupere[taille_code - 1] = octet;
        taille_code++;
        code_recupere = realloc(code_recupere, taille_code * sizeof(int));
        if (code_recupere == NULL) {
            printf("Echec de l'allocation\n");
            exit(EXIT_FAILURE);
        }
    }
    ecriture_caractere_decompresse(decompression, code_recupere, taille_code, mon_arbre);

    free(code_recupere);
    destruction_arbre(mon_arbre);
}
