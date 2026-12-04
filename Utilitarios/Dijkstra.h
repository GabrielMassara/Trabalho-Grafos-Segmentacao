#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <vector>

#include "Grafo.h"

using namespace std;

// Guarda o destino e o peso de um arco
struct Vizinho {
    int v;
    double peso;
};

// Guarda os vizinhos de cada vértice para facilitar a busca do Dijkstra.
// Assim, evita percorrer todas as arestas para encontrar os vizinhos.
// Em adj[u], ficam os arcos que saem de u.
struct GrafoAdj {
    int numeroVertices = 0;
    vector<vector<Vizinho>> adj;

    // Conta o total de arcos do grafo
    long long numeroArcos() const;
};

// Calcula o custo do caminho conforme a função f do artigo de Falcão, Stolfi e Lotufo:
//  SOMA (fsum): soma os pesos dos arcos do caminho.
//  MAXIMO (fmax): usa o maior peso do caminho; é o padrão da letra C.
enum class FuncaoCusto { SOMA, MAXIMO };

// Guarda uma entrada da fila da IFT.
// O campo "ordem" indica quando a entrada foi colocada na fila.
// Em caso de custos iguais, quem entrou primeiro tem prioridade.
struct EntradaFila {
    double custo;
    long long ordem;
    int vertice;
};

// Compara as entradas para retirar primeiro a de menor custo.
// Em caso de empate, retira a que entrou antes, sem considerar o número do vértice.
struct ComparadorFila {
    bool operator()(const EntradaFila& a, const EntradaFila& b) const {
        if (a.custo != b.custo) {
            return a.custo > b.custo;
        }
        return a.ordem > b.ordem;
    }
};

// Guarda os caminhos de menor custo encontrados pela IFT
struct ResultadoIFT {
    vector<double> custo;       // Custo do melhor caminho até cada vértice
    vector<int> predecessor;    // Vértice anterior no caminho (-1 para as raízes)
    vector<int> raiz;           // Semente de origem do caminho de cada vértice
    vector<int> rotulo;         // Posição da semente de origem no vetor "sementes"
};

// Converte as arestas do grafo em listas de vizinhos.
// Cada aresta vira dois arcos, um em cada sentido.
// Mantém os pesos originais das arestas.
GrafoAdj construirListaAdjacencia(const Grafo& grafo);

// Executa a IFT usando Dijkstra a partir de várias sementes.
//  As sementes começam com custo zero e os demais vértices com custo infinito.
//  Ao retirar u da fila, tenta encontrar um caminho de custo menor para cada vizinho v.
//    Se encontrar, v passa a ter u como anterior e recebe a mesma semente de origem.
// Cada vértice fica com a semente que o alcança com menor custo.
// Em caso de empate, sai da fila quem entrou antes. Um vértice só troca de semente
// se encontrar um custo menor; com custos iguais, mantém o primeiro caminho.
// O tempo de execução é O(E log V) com a fila de prioridade.
ResultadoIFT executarIFT(const GrafoAdj& grafo, const vector<int>& sementes, FuncaoCusto funcao);

#endif
