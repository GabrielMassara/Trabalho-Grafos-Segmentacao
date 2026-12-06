#ifndef UNION_FIND_H
#define UNION_FIND_H

#include <vector>

using namespace std;

struct UnionFind {
    vector<int> pai;
    vector<int> tamanhos;
    vector<double> diferencasInternas;

    UnionFind(int n) : pai(n), tamanhos(n, 1), diferencasInternas(n, 0) {
        for (int i = 0; i < n; i++) {
            pai[i] = i;
        }
    }

    // Compressão de caminhos: as próximas buscas chegam mais rápido à raiz.
    int find(int u) {
        if (pai[u] != u) {
            pai[u] = find(pai[u]);
        }
        return pai[u];
    }

    int tamanho(int u) {
        return tamanhos[find(u)];
    }

    double diferencaInterna(int u) {
        return diferencasInternas[find(u)];
    }

    // Preserva a escolha de representante usada pelas letras existentes.
    void unir(int u, int v) {
        int raizU = find(u);
        int raizV = find(v);

        if (raizU != raizV) {
            pai[raizV] = raizU;
            tamanhos[raizU] += tamanhos[raizV];
            if (diferencasInternas[raizV] > diferencasInternas[raizU]) {
                diferencasInternas[raizU] = diferencasInternas[raizV];
            }
        }
    }

    // Na letra A, peso é a última aresta aceita em ordem crescente.
    void unir(int u, int v, double peso) {
        int raizU = find(u);
        int raizV = find(v);

        if (raizU == raizV) {
            return;
        }

        // A componente menor aponta para a maior, mantendo a árvore rasa.
        if (tamanhos[raizU] < tamanhos[raizV]) {
            int auxiliar = raizU;
            raizU = raizV;
            raizV = auxiliar;
        }

        pai[raizV] = raizU;
        tamanhos[raizU] += tamanhos[raizV];
        diferencasInternas[raizU] = peso;
    }
};

#endif
