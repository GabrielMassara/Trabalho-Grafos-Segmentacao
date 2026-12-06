#include <iostream>
#include <cstdlib>
#include <vector>
#include <algorithm>

#include "Grafo.h"
#include "UnionFind.h"

#include "Kruskal.h"

using namespace std;

// Função de comparar para ordenar as arestas pelo peso
bool comparar(Aresta a, Aresta b) {
    return a.peso < b.peso;
}

Grafo kruskal(Grafo grafo) {
    Grafo agm(grafo.numeroVertices);

    // Inicializa a estrutura de Union-Find
    UnionFind uf(grafo.numeroVertices);

    // Ordena as arestas do grafo em ordem crescente de peso
    sort(grafo.arestas.begin(), grafo.arestas.end(), comparar);

    vector<Aresta> arestasOrdenadas = grafo.arestas; 

    // Para cada aresta do vetor ordenado
    for (const Aresta& aresta : arestasOrdenadas) {
        if(uf.find(aresta.u) != uf.find(aresta.v)) {
            // Adiciona a aresta no grafo da AGM
            agm.arestas.push_back(aresta);

            uf.unir(aresta.u, aresta.v);
        }

        // Verifica se a AGM já tem v-1 arestas do grafo original para parar
        if(agm.arestas.size() == (grafo.numeroVertices-1)) {
            return agm;
        }
    }

    return agm;
}
