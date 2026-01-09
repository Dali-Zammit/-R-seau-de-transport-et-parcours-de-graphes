#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "graph.h"
#include "dijkstra.h"
#include "sort.h"

/*
 Programme principal :
 - chargement du réseau
 - menu interactif
 - appels aux différentes fonctionnalités
 */

/* Affichage du menu principal */
static void afficher_menu(void) {
    printf("\n===== MENU RÉSEAU DE TRANSPORT =====\n");
    printf("1 - Afficher les informations d'une station\n");
    printf("2 - Lister les voisins d'une station\n");
    printf("3 - Calculer un chemin minimal\n");
    printf("4 - Tri des stations par degré\n");
    printf("0 - Quitter\n");
    printf("Votre choix : ");
}

/* Lecture sécurisée d'une chaîne */
static void lire_chaine(char* buffer, int size) {
    if (fgets(buffer, size, stdin)) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "");
    if (argc != 2) {
        fprintf(stderr, "Usage : %s metro.txt\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* Chargement du graphe */
    Graph* g = graph_load(argv[1]);
    if (!g) {
        fprintf(stderr, "Erreur lors du chargement du graphe.\n");
        return EXIT_FAILURE;
    }

    int choix;
    char input1[128], input2[128];

    do {
        afficher_menu();

        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n');
            printf("Entrée invalide.\n");
            continue;
        }
        getchar(); /* consommer le '\n' */

        switch (choix) {

            case 1:   /* Infos station */
                printf("Identifiant ou nom de la station : ");
                lire_chaine(input1, sizeof(input1));
                graph_print_station(g, graph_get_id(g, input1));
                break;

            case 2:   /* Voisins */
                printf("Identifiant ou nom de la station : ");
                lire_chaine(input1, sizeof(input1));
                graph_print_neighbors(g, graph_get_id(g, input1));
                break;

            case 3: { /* Dijkstra */
                printf("Station de départ : ");
                lire_chaine(input1, sizeof(input1));
                printf("Station d'arrivée : ");
                lire_chaine(input2, sizeof(input2));

                int src = graph_get_id(g, input1);
                int dst = graph_get_id(g, input2);

                if (src == -1 || dst == -1) {
                    printf("Station inconnue.\n");
                } else {
                    dijkstra_print_path(g, src, dst);
                }
                break;
            }
            case 4: {
                long comparisons, swaps;

                StationDegree* arr = compute_station_degrees(g);
                selection_sort(arr, g->nb_stations, &comparisons, &swaps);
                print_sorted_stations(g, arr, g->nb_stations);

                printf("\nStatistiques du tri :\n");
                printf("Comparaisons : %ld\n", comparisons);
                printf("Permutations : %ld\n", swaps);

                free(arr);
                break;
            }


            case 0:
                printf("Fin du programme.\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);

    graph_free(g);
    return EXIT_SUCCESS;
}
