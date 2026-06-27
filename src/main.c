// Point d'entrée : interface en ligne de commande pour compresser ou décompresser un fichier.
// Auteur : Emery Guendehou
// Projet réalisé en binôme dans un cadre universitaire.

#include "huffman.h"

int choix = 0, BON = 0; // Choix de l'utilisateur.

int main(void) {
    system("clear");
    printf("\t\t\t\t\t\t\tAlgorithme de compression et de decompression suivant la methode de Huffman.\n\n"
           "\t\t\t\t\t\t\t\t\t\tQue souhaitez-vous faire ?\n\n"
           "\t\t\t\t\t\t\t\t1] Compresser un fichier ?\t2] Decompresser un fichier ?\n\n"
           "\t\t\t\t\t\t\t\t\t\tSaisissez votre choix : ");

    while (choix < 1 || choix > 2 || BON != 1) { // Tant que la saisie est invalide...
        BON = scanf("%d", &choix);
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {} // Vide le tampon des caractères non numériques.

        if (choix < 1 || choix > 2)
            printf("Choix impossible ! Faites un choix entre les options 1 et 2 : ");
    }

    if (choix == 1) {
        char fichier_a_compresser[50] = {0}, fichier_compresse[50] = {0};

        printf("Veuillez entrer le nom du fichier a compresser (sans espace) : ");
        scanf("%49s", fichier_a_compresser);

        FILE *fichier = fopen(fichier_a_compresser, "r");
        if (fichier == NULL) {
            printf("Ouverture de %s impossible.\n", fichier_a_compresser);
            exit(EXIT_FAILURE);
        }

        strcpy(fichier_compresse, fichier_a_compresser);
        strcat(fichier_compresse, ".bin");

        FILE *fichier2 = fopen(fichier_compresse, "wb");
        if (fichier2 == NULL) {
            printf("Ouverture du fichier contenant la compression impossible.\n");
            fclose(fichier);
            exit(EXIT_FAILURE);
        }

        int nombre_de_caracteres = nombre_caracteres_ascii(fichier);
        fseek(fichier, 0, SEEK_SET); // Retour au début du fichier.
        char caracteres[nombre_de_caracteres];
        int occurences[nombre_de_caracteres];
        for (int i = 0; i < nombre_de_caracteres; i++) { occurences[i] = 0; caracteres[i] = 0; }

        stockage_des_caracteres(fichier, nombre_de_caracteres, caracteres);
        fseek(fichier, 0, SEEK_SET);
        occurence_des_caracteres(fichier, caracteres, nombre_de_caracteres, occurences);
        fseek(fichier, 0, SEEK_SET);

        Arbre_t *arbre = creation_de_larbre_de_huffman(occurences, caracteres, nombre_de_caracteres);
        Dictionnaire_t **dico = generation_du_code_de_huffman(nombre_de_caracteres, arbre, caracteres, occurences);
        compression_fichier(dico, fichier, fichier2, nombre_de_caracteres);

        suppression_dictionnaire(dico, nombre_de_caracteres);
        destruction_arbre(arbre);
        fclose(fichier);
        fclose(fichier2);
        printf("Compression terminee.\n");
    } else if (choix == 2) {
        char fichier_a_decompresser[50] = {0}, *fichier_decompresse;

        printf("Veuillez entrer le nom du fichier a decompresser (sans espace) : ");
        scanf("%49s", fichier_a_decompresser);

        FILE *fichier = fopen(fichier_a_decompresser, "rb");
        if (fichier == NULL) {
            printf("Ouverture de %s impossible.\n", fichier_a_decompresser);
            exit(EXIT_FAILURE);
        }

        fichier_decompresse = strtok(fichier_a_decompresser, ".");
        strcat(fichier_decompresse, "_decompresse");

        FILE *fichier2 = fopen(fichier_decompresse, "w");
        if (fichier2 == NULL) {
            printf("Ouverture du fichier contenant la decompression impossible.\n");
            fclose(fichier);
            exit(EXIT_FAILURE);
        }

        decompression_fichier(fichier, fichier2);
        fclose(fichier);
        fclose(fichier2);
        printf("Decompression terminee.\n");
    }
    return 0;
}
