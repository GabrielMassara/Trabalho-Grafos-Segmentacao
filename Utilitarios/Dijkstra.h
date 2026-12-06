#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <vector>

#include "Grafo.h"

using namespace std;

// Um arco que sai de um vértice: guarda o vértice de destino e o peso do arco
struct Vizinho {
    int v;
    double peso;
};

// Grafo em lista de adjacência. O Dijkstra precisa listar rápido os vizinhos de um vértice,
// coisa que o vetor de arestas do Grafo (usado no Kruskal) não permite sem percorrer todas as arestas.
// adj[u] = lista de arcos que saem de u
struct GrafoAdj {
    int numeroVertices = 0;
    vector<vector<Vizinho>> adj;

    // Quantidade total de arcos do grafo
    long long numeroArcos() const;
};

// Função de custo de caminho (f no artigo de Falcão, Stolfi e Lotufo):
//  SOMA   (fsum): f(caminho) = soma dos pesos dos arcos   -> Dijkstra clássico (caminho mínimo)
//  MAXIMO (fmax): f(caminho) = maior peso dentre os arcos -> caminho "minimax" (padrão no programa da Letra C)
enum class FuncaoCusto { SOMA, MAXIMO };

// Entrada da fila de prioridade da IFT.
// "ordem" é um contador de inserção: quanto menor, mais cedo a entrada foi colocada na fila.
// Ele é usado para o desempate FIFO entre entradas com o mesmo custo.
struct EntradaFila {
    double custo;
    long long ordem;
    int vertice;
};

// Comparador do Min-Heap (std::priority_queue): sai primeiro a entrada de menor custo;
// em caso de empate sai a que foi inserida primeiro (FIFO), independentemente do id do vértice.
struct ComparadorFila {
    bool operator()(const EntradaFila& a, const EntradaFila& b) const {
        if (a.custo != b.custo) {
            return a.custo > b.custo;
        }
        return a.ordem > b.ordem;
    }
};

// Resultado da IFT: a floresta de caminhos ótimos
struct ResultadoIFT {
    vector<double> custo;       // Custo do melhor caminho até cada vértice
    vector<int> predecessor;    // Pai do vértice na floresta (-1 para as raízes)
    vector<int> raiz;           // Vértice-semente que conquistou cada vértice
    vector<int> rotulo;         // Índice (no vetor "sementes") da semente que conquistou o vértice
};

// Converte o Grafo (vetor de arestas) para lista de adjacência.
// Cada aresta (u, v) vira dois arcos (u->v e v->u), pois o grafo da imagem não é direcionado.
// Os pesos dos arcos são exatamente os pesos originais das arestas.
GrafoAdj construirListaAdjacencia(const Grafo& grafo);

// Image Foresting Transform = Dijkstra com várias origens (as sementes).
//  - todas as sementes entram na fila com custo 0 e os demais vértices começam com custo infinito
//  - ao tirar da fila o vértice u de menor custo, tentamos melhorar o custo de cada vizinho v;
//    se melhorar, v passa a ser "filho" de u e herda a raiz/rótulo de u (a semente "conquista" v)
// Como as sementes competem entre si, cada vértice pertence à semente que o alcança com menor custo.
// Desempate: com custos iguais sai da fila quem entrou primeiro (FIFO) e um vértice só muda de dono
// quando o novo custo é estritamente menor, então o primeiro caminho encontrado é mantido.
// Complexidade: O(E log V) com fila de prioridade binária.
ResultadoIFT executarIFT(const GrafoAdj& grafo, const vector<int>& sementes, FuncaoCusto funcao);

#endif
