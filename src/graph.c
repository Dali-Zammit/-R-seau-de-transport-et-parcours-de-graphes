#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "graph.h"

#define MAX_LINE 256 /* taille max d'une ligne du fichier d'entrée */

/*
 * Module de gestion du graphe :
 * - chargement depuis un fichier texte
 * - stockage sous forme de listes d'adjacence
 * - accès aux stations par identifiant ou par nom
 */

static char* strdup_safe(const char* s) {
    char* p = malloc(strlen(s) + 1);
    if (!p) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    strcpy(p, s);
    return p;
}

static int count_stations(FILE* f) {
    char line[MAX_LINE];
    int max_id = -1;

    while (fgets(line, MAX_LINE, f)) {
        if (line[0] == '#' || strlen(line) < 2)
            continue;

        if (strncmp(line, "STATION;", 8) == 0) {
            strtok(line, ";");
            char* token = strtok(NULL, ";");

            if (token && isdigit((unsigned char)token[0])) {
                int id = atoi(token);
                if (id > max_id)
                    max_id = id;
            }
        }
    }
    rewind(f);
    return max_id + 1;
}
/*
 * Charge un graphe depuis un fichier texte.
 * Le fichier est parcouru une première fois pour déterminer
 * le nombre de stations, puis une seconde fois pour remplir
 * les structures.
 */

Graph* graph_load(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        perror("fopen");
        return NULL;
    }

    Graph* g = malloc(sizeof(Graph));
    g->nb_stations = count_stations(f);
    g->stations = calloc(g->nb_stations, sizeof(Station));
    g->table_noms = hash_create(g->nb_stations * 2);

    char line[MAX_LINE];

    while (fgets(line, MAX_LINE, f)) {
        if (line[0] == '#' || strlen(line) < 2)
            continue;

        if (strncmp(line, "STATION;", 8) == 0) {
            strtok(line, ";");
            char* id_str = strtok(NULL, ";");
            char* nom = strtok(NULL, "\n");

            if (!id_str || !nom || !isdigit((unsigned char)id_str[0]))
                continue;

            int id = atoi(id_str);
            if (id < 0 || id >= g->nb_stations)
                continue;

            if (g->stations[id].nom)
                free(g->stations[id].nom);

            g->stations[id].id = id;
            g->stations[id].nom = strdup_safe(nom);
            hash_insert(g->table_noms, nom, id);
        }

        else if (strncmp(line, "EDGE;", 5) == 0) {
            strtok(line, ";");
            char* src_str = strtok(NULL, ";");
            char* dst_str = strtok(NULL, ";");
            char* t_str   = strtok(NULL, "\n");

            if (!src_str || !dst_str || !t_str)
                continue;

            if (!isdigit((unsigned char)src_str[0]) ||
                !isdigit((unsigned char)dst_str[0]) ||
                !isdigit((unsigned char)t_str[0]))
                continue;

            int src = atoi(src_str);
            int dst = atoi(dst_str);
            int temps = atoi(t_str);

            if (temps <= 0)
                continue;
            if (src < 0 || src >= g->nb_stations)
                continue;
            if (dst < 0 || dst >= g->nb_stations)
                continue;
            if (!g->stations[src].nom || !g->stations[dst].nom)
                continue;

            if (!graph_edge_exists(&g->stations[src], dst))
                graph_add_edge(g, src, dst, temps);
        }
    }

    fclose(f);
    return g;
}

/* Retourne 1 si un arc src -> dest existe déjà (évite les doublons),
 * 0 sinon. Recherche linéaire dans la liste d'adjacence. 
 */
int graph_edge_exists(Station* s, int dest) {
    Arc* a = s->adj;
    while (a) {
        if (a->dest == dest)
            return 1;
        a = a->next;
    }
    return 0;
}
/* Ajoute un arc sortant src -> dest avec un poids "temps".
 * Insertion en tête de liste (O(1)). 
 */
void graph_add_edge(Graph* g, int src, int dest, int temps) {
    Arc* a = malloc(sizeof(Arc));
    a->dest = dest;
    a->temps = temps;
    a->next = g->stations[src].adj;
    g->stations[src].adj = a;
}

void graph_print_station(Graph* g, int id) {
    if (!g || id < 0 || id >= g->nb_stations || !g->stations[id].nom) {
        printf("Station invalide.\n");
        return;
    }

    Station* s = &g->stations[id];
    int degre = 0;
    Arc* a = s->adj;
    while (a) {
        degre++;
        a = a->next;
    }

    printf("Station %d\nNom : %s\nDegré : %d\n",
           s->id, s->nom, degre);
}

void graph_print_neighbors(Graph* g, int id) {
    if (!g || id < 0 || id >= g->nb_stations || !g->stations[id].nom) {
        printf("Station invalide.\n");
        return;
    }

    Station* s = &g->stations[id];
    Arc* a = s->adj;

    printf("Voisins de %s (%d) :\n", s->nom, s->id);
    while (a) {
        Station* v = &g->stations[a->dest];
        printf("  -> %d - %s (%d min)\n",
               v->id, v->nom, a->temps);
        a = a->next;
    }
}

/* Convertit une entrée utilisateur en identifiant de station.
 * - si l'entrée commence par un chiffre : interprétée comme id
 *  - sinon : recherche dans la table de hachage par nom
 *  Retourne -1 si inconnu. 
 */
int graph_get_id(Graph* g, const char* input) {
    if (!g || !input)
        return -1;

    if (isdigit((unsigned char)input[0]))
        return atoi(input);

    return hash_search(g->table_noms, input);
}

void graph_free(Graph* g) {
    if (!g)
        return;

    for (int i = 0; i < g->nb_stations; i++) {
        free(g->stations[i].nom);
        Arc* a = g->stations[i].adj;
        while (a) {
            Arc* tmp = a;
            a = a->next;
            free(tmp);
        }
    }

    hash_free(g->table_noms);
    free(g->stations);
    free(g);
}
