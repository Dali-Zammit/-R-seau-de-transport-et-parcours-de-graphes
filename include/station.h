#ifndef STATION_H
#define STATION_H

typedef struct Arc {
    int dest;
    int temps;
    struct Arc* next;
} Arc;

typedef struct Station {
    int id;
    char* nom;
    Arc* adj;          // liste d’adjacence
} Station;

#endif
