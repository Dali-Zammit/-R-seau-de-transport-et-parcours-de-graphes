#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "dijkstra.h"

#define INF INT_MAX

/* - Trouve le sommet non visité avec la plus petite distance
   - Retourne -1 s'il n'existe plus de sommet atteignable. */
static int min_distance(int* dist, int* visited, int n) {
    int min = INF;
    int index = -1;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && dist[i] < min) {
            min = dist[i];
            index = i;
        }
    }
    return index;
}

/* Algorithme de Dijkstra :
 * Calcule les plus courts chemins depuis "source" vers toutes les stations.
 * dist[v] = distance minimale en minutes
 * pred[v] = prédécesseur de v dans le chemin minimal (-1 si aucun)
 */
void dijkstra(Graph* g, int source, int* dist, int* pred) {
    int n = g->nb_stations;
    int visited[n];

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        pred[i] = -1;
        visited[i] = 0;
    }

    dist[source] = 0;

    for (int i = 0; i < n; i++) {
        int u = min_distance(dist, visited, n);
        if (u == -1)
            break;

        visited[u] = 1;

        Arc* a = g->stations[u].adj;
        while (a) {
            int v = a->dest;
            int w = a->temps;

            if (!visited[v] && dist[u] != INF &&
                dist[u] + w < dist[v]) {

                dist[v] = dist[u] + w;
                pred[v] = u;
            }
            a = a->next;
        }
    }
}

/* Affichage du chemin source -> target */
void dijkstra_print_path(Graph* g, int source, int target) {
    if (source < 0 || source >= g->nb_stations ||
        target < 0 || target >= g->nb_stations) {
        printf("Station invalide.\n");
        return;
    }

    int n = g->nb_stations;
    int dist[n];
    int pred[n];

    dijkstra(g, source, dist, pred);

    if (dist[target] == INF) {
        printf("Aucun chemin entre %s et %s.\n",
               g->stations[source].nom,
               g->stations[target].nom);
        return;
    }

    /* Reconstruction du chemin */
    int path[n];
    int len = 0;
    for (int v = target; v != -1; v = pred[v])
        path[len++] = v;

    printf("Chemin minimal (%d minutes) :\n", dist[target]);

    for (int i = len - 1; i >= 0; i--) {
        printf("%s", g->stations[path[i]].nom);
        if (i > 0)
            printf(" -> ");
    }
    printf("\n");
}
