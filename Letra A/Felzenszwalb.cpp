#include "Felzenszwalb.h"
#include "UnionFind.h"

#include <algorithm>

vector<int> segmentarFelzenszwalb(Grafo grafo, double k) {
    UnionFind componentes(grafo.numeroVertices);

    // Como em Kruskal, processamos primeiro as arestas mais leves.
    // O desempate pelos vértices torna a execução reproduzível.
    sort(grafo.arestas.begin(), grafo.arestas.end(), [](const Aresta& a, const Aresta& b) {
        if (a.peso != b.peso) return a.peso < b.peso;
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
    });

    for (const Aresta& aresta : grafo.arestas) {
        int primeira = componentes.find(aresta.u);
        int segunda = componentes.find(aresta.v);

        // Arestas internas não alteram a partição e formariam ciclos.
        if (primeira == segunda) continue;

        // A tolerância k/|C| diminui conforme a componente cresce.
        double limitePrimeira = componentes.diferencaInterna(primeira) + k / componentes.tamanho(primeira);
        double limiteSegunda = componentes.diferencaInterna(segunda) + k / componentes.tamanho(segunda);

        // Diferente de Kruskal, a união depende também do menor limiar.
        // A maior aresta da nova árvore é esta, pois a ordem é crescente.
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
