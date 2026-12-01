#ifndef UNION_FIND_H
#define UNION_FIND_H

#include <vector>

using namespace std;

struct UnionFind {

    vector<int> pai;

    // Construtor
    UnionFind(int n) {
        pai.resize(n);

        for (int i = 0; i < n; i++) {
            pai[i] = i;
        }
    }

    // Encontra a raiz do conjunto
    int find(int u) {
        if (pai[u] == u) {
            return u;
        }

        return find(pai[u]);
    }

    // Une dois conjuntos
    void unir(int u, int v) {
        int raizU = find(u);
        int raizV = find(v);

        if (raizU != raizV) {
            pai[raizV] = raizU;
        }
    }
};

#endif