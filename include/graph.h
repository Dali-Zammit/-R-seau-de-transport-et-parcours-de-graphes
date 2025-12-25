#ifndef GRAPH_H
#define GRAPH_H

#include "station.h"
#include "hash.h"

typedef struct Graph {
    Station* stations;
    int nb_stations;
    HashTable* table_noms;
} Graph;

Graph* graph_load(const char* filename);
void graph_free(Graph* g);

int graph_edge_exists(Station* s, int dest);
void graph_add_edge(Graph* g, int src, int dest, int temps);

/* Affichage */
void graph_print_station(Graph* g, int id);
void graph_print_neighbors(Graph* g, int id);

/* Recherche ID ou nom */
int graph_get_id(Graph* g, const char* input);

#endif
