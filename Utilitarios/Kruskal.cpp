#include <iostream>
#include <cstdlib>
#include <vector>
#include <algorithm>

#include "Grafo.h"
#include "UnionFind.h"

#include "Kruskal.h"

using namespace std;

// Compara os pesos para ordenar as arestas
bool comparar(Aresta a, Aresta b) {
    return a.peso < b.peso;
}

Grafo kruskal(Grafo grafo) {
    Grafo agm(grafo.numeroVertices);

    // Inicializa o Union-Find
    UnionFind uf(grafo.numeroVertices);

    // Ordena as arestas do menor para o maior peso
    sort(grafo.arestas.begin(), grafo.arestas.end(), comparar);

    vector<Aresta> arestasOrdenadas = grafo.arestas; 

    // Percorre as arestas em ordem de peso
    for (const Aresta& aresta : arestasOrdenadas) {
        if(uf.find(aresta.u) != uf.find(aresta.v)) {
            // Adiciona a aresta à AGM
            agm.arestas.push_back(aresta);

            uf.unir(aresta.u, aresta.v);
        }

        // Encerra quando a AGM tem uma aresta a menos que a quantidade de vértices
        if(agm.arestas.size() == (grafo.numeroVertices-1)) {
            return agm;
        }
    }

    return agm;
}
