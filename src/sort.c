#include <stdio.h>
#include <stdlib.h>
#include "sort.h"

/* Construit un tableau (id_station, degré) où le degré correspond
 * ici au nombre d'arcs sortants (degré sortant).
 */
StationDegree* compute_station_degrees(Graph* g) {
    StationDegree* arr = malloc(g->nb_stations * sizeof(StationDegree));
    if (!arr) return NULL;

    for (int i = 0; i < g->nb_stations; i++) {
        arr[i].station_id = i;
        arr[i].degree = 0;

        Arc* a = g->stations[i].adj;
        while (a) {
            arr[i].degree++;   // arcs sortants uniquement
            a = a->next;
        }
    }
    return arr;
}
/* Tri par sélection décroissant sur le champ degree.
 * comparisons compte les comparaisons entre degrés,
 * swaps compte les échanges effectués.
 */
void selection_sort(StationDegree* arr, int n,
                    long* comparisons, long* swaps) {

    *comparisons = 0;
    *swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        int max = i;

        for (int j = i + 1; j < n; j++) {
            (*comparisons)++;
            if (arr[j].degree > arr[max].degree) {
                max = j;
            }
        }

        if (max != i) {
            StationDegree tmp = arr[i];
            arr[i] = arr[max];
            arr[max] = tmp;
            (*swaps)++;
        }
    }
}

void print_sorted_stations(Graph* g, StationDegree* arr, int n) {
    printf("\nStations triées par degré décroissant :\n");
    printf("--------------------------------------\n");

    for (int i = 0; i < n; i++) {
        int id = arr[i].station_id;
        if (g->stations[id].nom) {
            printf("%-35s | degré = %d\n",
                   g->stations[id].nom,
                   arr[i].degree);
        }
    }
}
