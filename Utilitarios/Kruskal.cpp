#include <iostream>
#include <cstdlib>
#include <vector>
#include <algorithm>

#include "Grafo.h"
#include "UnionFind.h"

#include "Kruskal.h"

using namespace std;

// funcao de comparar para ordenar as arestas pelo peso
bool comparar(Aresta a, Aresta b) {
    return a.peso < b.peso;
}

Grafo kruskal(Grafo grafo) {
    Grafo agm(grafo.numeroVertices);

    // inicializa a estrutura de union find
    UnionFind uf(grafo.numeroVertices);

    // ordena as arestas do grafo em ordem crescente de peso
    sort(grafo.arestas.begin(), grafo.arestas.end(), comparar);

    vector<Aresta> arestasOrdenadas = grafo.arestas; 

    // para cada aresta do vetor ordenado
    for (const Aresta& aresta : arestasOrdenadas) {
        if(uf.find(aresta.u) != uf.find(aresta.v)) {
            // adiciona a aresta no grafo da AGM
            agm.arestas.push_back(aresta);

            uf.unir(aresta.u, aresta.v);
        }

        // verifica se a agm ja tem v-1 arestas do grafo original para parar
        if(agm.arestas.size() == (grafo.numeroVertices-1)) {
            return agm;
        }
    }

    return agm;
}