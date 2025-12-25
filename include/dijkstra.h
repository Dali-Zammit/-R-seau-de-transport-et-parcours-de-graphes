#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graph.h"

void dijkstra(Graph* g, int source, int* dist, int* pred);
void dijkstra_print_path(Graph* g, int source, int target);

#endif
