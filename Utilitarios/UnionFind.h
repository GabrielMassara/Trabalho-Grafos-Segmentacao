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

    // Encurta os caminhos para chegar mais rápido à raiz nas próximas buscas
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

    // Mantém a escolha da raiz usada pelas letras B e C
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

    // Usa o peso da última aresta aceita na letra A, seguindo a ordem crescente
    void unir(int u, int v, double peso) {
        int raizU = find(u);
        int raizV = find(v);

        if (raizU == raizV) {
            return;
        }

        // Liga o grupo menor ao maior para evitar caminhos longos até a raiz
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
