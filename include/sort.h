#ifndef SORT_H
#define SORT_H

#include "graph.h"

typedef struct {
    int station_id;
    int degree;
} StationDegree;

/* calcul du degré */
StationDegree* compute_station_degrees(Graph* g);

/* tri par sélection */
void selection_sort(StationDegree* arr, int n,
                    long* comparisons, long* swaps);

/* affichage */
void print_sorted_stations(Graph* g, StationDegree* arr, int n);

#endif