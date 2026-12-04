#include "Felzenszwalb.h"
#include "UnionFind.h"

#include <algorithm>

vector<int> segmentarFelzenszwalb(Grafo grafo, double k) {
    UnionFind componentes(grafo.numeroVertices);

    // Processa primeiro as arestas de menor peso, como em Kruskal.
    // Usa os vértices para desempatar e manter o mesmo resultado nas execuções.
    sort(grafo.arestas.begin(), grafo.arestas.end(), [](const Aresta& a, const Aresta& b) {
        if (a.peso != b.peso) return a.peso < b.peso;
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
    });

    for (const Aresta& aresta : grafo.arestas) {
        int primeira = componentes.find(aresta.u);
        int segunda = componentes.find(aresta.v);

        // Ignora arestas entre vértices que já estão no mesmo grupo
        if (primeira == segunda) continue;

        // A tolerância k dividida pelo tamanho do grupo diminui conforme ele cresce
        double limitePrimeira = componentes.diferencaInterna(primeira) + k / componentes.tamanho(primeira);
        double limiteSegunda = componentes.diferencaInterna(segunda) + k / componentes.tamanho(segunda);

        // Junta os grupos apenas se o peso não ultrapassar nenhum dos dois limites.
        // A aresta atual tem o maior peso do grupo unido, pois a ordem é crescente.
        if (aresta.peso <= min(limitePrimeira, limiteSegunda)) {
            componentes.unir(primeira, segunda, aresta.peso);
        }
    }

    vector<int> rotulos(grafo.numeroVertices);
    for (int vertice = 0; vertice < grafo.numeroVertices; vertice++) {
        rotulos[vertice] = componentes.find(vertice);
    }
    return rotulos;
}
