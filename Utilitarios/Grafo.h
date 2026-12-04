#ifndef GRAFO_H
#define GRAFO_H

#include <vector>

using namespace std;

// Guarda os dois vértices de uma aresta e seu peso
struct Aresta {
    int u;
    int v;
    double peso;
};

// Guarda a quantidade de vértices e as arestas do grafo
struct Grafo {
    int numeroVertices;
    vector<Aresta> arestas;
};

#endif
