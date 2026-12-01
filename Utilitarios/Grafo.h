#ifndef GRAFO_H
#define GRAFO_H

#include <vector>

using namespace std;

// struct para a aresta. Recebe dois vertices e possui um peso
struct Aresta {
    int u;
    int v;
    double peso;
};

// struct do grafo. Ele possui um vetor de arestas
struct Grafo {
    int numeroVertices;
    vector<Aresta> arestas;
};

#endif
