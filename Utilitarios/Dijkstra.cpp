#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

#include "Grafo.h"

#include "Dijkstra.h"

using namespace std;

long long GrafoAdj::numeroArcos() const {
    long long total = 0;

    for (const vector<Vizinho>& lista : adj) {
        total += lista.size();
    }

    return total;
}

GrafoAdj construirListaAdjacencia(const Grafo& grafo) {
    GrafoAdj grafoAdj;
    grafoAdj.numeroVertices = grafo.numeroVertices;
    grafoAdj.adj.assign(grafo.numeroVertices, vector<Vizinho>());

    // Conta os vizinhos de cada vértice para reservar o espaço necessário
    vector<int> grau(grafo.numeroVertices, 0);
    for (const Aresta& aresta : grafo.arestas) {
        grau[aresta.u]++;
        grau[aresta.v]++;
    }
    for (int i = 0; i < grafo.numeroVertices; i++) {
        grafoAdj.adj[i].reserve(grau[i]);
    }

    // Cria um arco de ida e outro de volta para cada aresta
    for (const Aresta& aresta : grafo.arestas) {
        grafoAdj.adj[aresta.u].push_back({aresta.v, aresta.peso});
        grafoAdj.adj[aresta.v].push_back({aresta.u, aresta.peso});
    }

    return grafoAdj;
}

ResultadoIFT executarIFT(const GrafoAdj& grafo, const vector<int>& sementes, FuncaoCusto funcao) {
    const double INFINITO = numeric_limits<double>::infinity();
    const int n = grafo.numeroVertices;

    ResultadoIFT resultado;
    resultado.custo.assign(n, INFINITO);
    resultado.predecessor.assign(n, -1);
    resultado.raiz.assign(n, -1);
    resultado.rotulo.assign(n, -1);

    // Processa primeiro o menor custo; em caso de empate, quem entrou antes na fila
    priority_queue<EntradaFila, vector<EntradaFila>, ComparadorFila> fila;

    // Conta a ordem de entrada na fila para desempatar custos iguais
    long long proximaOrdem = 0;

    // Inicia todas as sementes com custo zero
    for (int i = 0; i < sementes.size(); i++) {
        int semente = sementes[i];

        // Ignora sementes repetidas
        if (resultado.custo[semente] == 0) {
            continue;
        }

        resultado.custo[semente] = 0;
        resultado.raiz[semente] = semente;
        resultado.rotulo[semente] = i;
        fila.push({0.0, proximaOrdem++, semente});
    }

    // Marca os vértices que já tiveram o custo final definido
    vector<bool> fechado(n, false);

    while (!fila.empty()) {
        EntradaFila entrada = fila.top();
        fila.pop();

        const int u = entrada.vertice;
        const double custoU = entrada.custo;

        // Ignora a entrada se o vértice já foi finalizado
        // ou se encontrou um custo menor depois que ela entrou na fila.
        if (fechado[u] || custoU > resultado.custo[u]) {
            continue;
        }
        fechado[u] = true;

        // Tenta encontrar um custo menor para cada vizinho de u
        for (const Vizinho& vizinho : grafo.adj[u]) {
            const int v = vizinho.v;

            if (fechado[v]) {
                continue;
            }

            double novoCusto;
            if (funcao == FuncaoCusto::SOMA) {
                novoCusto = custoU + vizinho.peso;
            } else {
                novoCusto = max(custoU, vizinho.peso);
            }

            // Atualiza v quando o caminho por u tem custo menor.
            // Se os custos forem iguais, mantém o primeiro caminho encontrado.
            if (novoCusto < resultado.custo[v]) {
                resultado.custo[v] = novoCusto;
                resultado.predecessor[v] = u;
                resultado.raiz[v] = resultado.raiz[u];
                resultado.rotulo[v] = resultado.rotulo[u];
                fila.push({novoCusto, proximaOrdem++, v});
            }
        }
    }

    return resultado;
}
