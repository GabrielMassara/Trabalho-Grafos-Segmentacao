#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <vector>

#include "Grafo.h"

using namespace std;

// Um arco que sai de um vertice: guarda o vertice de destino e o peso do arco
struct Vizinho {
    int v;
    double peso;
};

// Grafo em LISTA DE ADJACENCIA. O Dijkstra precisa listar rapido os vizinhos de um vertice,
// coisa que o vetor de arestas do Grafo (usado no Kruskal) nao permite sem percorrer todas as arestas.
// adj[u] = lista de arcos que saem de u
struct GrafoAdj {
    int numeroVertices = 0;
    vector<vector<Vizinho>> adj;

    // quantidade total de arcos do grafo
    long long numeroArcos() const;
};

// Funcao de custo de caminho (f no artigo de Falcao, Stolfi e Lotufo):
//  SOMA   (fsum): f(caminho) = soma dos pesos dos arcos   -> Dijkstra classico (caminho minimo)
//  MAXIMO (fmax): f(caminho) = maior peso dentre os arcos -> caminho "minimax" (padrao no programa da Letra C)
enum class FuncaoCusto { SOMA, MAXIMO };

// Entrada da fila de prioridade da IFT.
// "ordem" e um contador de insercao: quanto menor, mais cedo a entrada foi colocada na fila.
// Ele e usado para o desempate FIFO entre entradas com o mesmo custo.
struct EntradaFila {
    double custo;
    long long ordem;
    int vertice;
};

// Comparador do Min-Heap (std::priority_queue): sai primeiro a entrada de menor custo;
// em caso de empate sai a que foi inserida primeiro (FIFO), independentemente do id do vertice.
struct ComparadorFila {
    bool operator()(const EntradaFila& a, const EntradaFila& b) const {
        if (a.custo != b.custo) {
            return a.custo > b.custo;
        }
        return a.ordem > b.ordem;
    }
};

// Resultado da IFT: a floresta de caminhos otimos
struct ResultadoIFT {
    vector<double> custo;       // custo do melhor caminho ate cada vertice
    vector<int> predecessor;    // pai do vertice na floresta (-1 para as raizes)
    vector<int> raiz;           // vertice-semente que conquistou cada vertice
    vector<int> rotulo;         // indice (no vetor "sementes") da semente que conquistou o vertice
};

// Converte o Grafo (vetor de arestas) para lista de adjacencia.
// Cada aresta (u, v) vira dois arcos (u->v e v->u), pois o grafo da imagem nao e direcionado.
// Os pesos dos arcos sao exatamente os pesos originais das arestas.
GrafoAdj construirListaAdjacencia(const Grafo& grafo);

// Image Foresting Transform = Dijkstra com VARIAS origens (as sementes).
//  - todas as sementes entram na fila com custo 0 e os demais vertices comecam com custo infinito
//  - ao tirar da fila o vertice u de menor custo, tentamos melhorar o custo de cada vizinho v;
//    se melhorar, v passa a ser "filho" de u e herda a raiz/rotulo de u (a semente "conquista" v)
// Como as sementes competem entre si, cada vertice pertence a semente que o alcanca com menor custo.
// Desempate: com custos iguais sai da fila quem entrou primeiro (FIFO) e um vertice so muda de dono
// quando o novo custo e estritamente menor, entao o primeiro caminho encontrado e mantido.
// Complexidade: O(E log V) com fila de prioridade binaria.
ResultadoIFT executarIFT(const GrafoAdj& grafo, const vector<int>& sementes, FuncaoCusto funcao);

#endif
