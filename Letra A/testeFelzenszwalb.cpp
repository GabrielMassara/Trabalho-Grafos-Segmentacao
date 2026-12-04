#include "Felzenszwalb.h"
#include "Imagem.h"
#include "UnionFind.h"

#include <cmath>
#include <iostream>
#include <set>

int main() {
    int falhas = 0;
    auto verificar = [&](bool condicao, const char* descricao) {
        if (!condicao) {
            std::cerr << "FALHA: " << descricao << '\n';
            ++falhas;
        }
    };

    // Verifica se os dois primeiros grupos ficam separados: 4 > min(3, 4)
    Grafo grafo{5, {{1, 2, 4}, {2, 3, 2}, {0, 1, 1}, {0, 3, 8}}};
    vector<int> rotulos = segmentarFelzenszwalb(grafo, 4);
    verificar(rotulos.size() == 5, "todos os vértices têm rótulo");
    verificar(rotulos[0] == rotulos[1] && rotulos[2] == rotulos[3], "uniões esperadas");
    verificar(rotulos[0] != rotulos[2] && rotulos[4] != rotulos[0] && rotulos[4] != rotulos[2], "rejeição e vértice isolado");

    // Verifica se os grupos são unidos quando o peso é igual ao limite
    Grafo limite{2, {{0, 1, 4}}};
    auto iguais = segmentarFelzenszwalb(limite, 4);
    verificar(iguais[0] == iguais[1], "união no limite");

    // Verifica se a união original mantém a raiz do primeiro argumento
    UnionFind legado(4);
    legado.unir(0, 1);
    legado.unir(2, 0);
    verificar(legado.find(1) == 2, "comportamento original do Union-Find");

    UnionFind componentes(4);
    componentes.unir(0, 1, 1);
    componentes.unir(2, 3, 2);
    componentes.unir(0, 2, 4);
    verificar(componentes.tamanho(3) == 4, "tamanho atualizado");
    verificar(componentes.diferencaInterna(3) == 4, "diferença interna atualizada");

    // Verifica se a imagem 2x2 tem 4 arestas com quatro vizinhos e 6 com oito
    cv::Mat imagem(2, 2, CV_8UC1);
    imagem.at<uchar>(0, 0) = 0;
    imagem.at<uchar>(0, 1) = 10;
    imagem.at<uchar>(1, 0) = 20;
    imagem.at<uchar>(1, 1) = 30;
    Grafo quatro = construirGrafoEscalaCinza(imagem);
    Grafo oito = construirGrafoEscalaCinza(imagem, true);
    verificar(quatro.arestas.size() == 4 && oito.arestas.size() == 6, "vizinhanças 4 e 8");
    std::set<std::pair<int, int>> pares;
    for (const auto& aresta : oito.arestas) {
        pares.insert({std::min(aresta.u, aresta.v), std::max(aresta.u, aresta.v)});
    }
    verificar(pares.size() == 6, "arestas sem duplicação");
    verificar(calcularPesoColorido(cv::Vec3b(0, 0, 0), cv::Vec3b(3, 4, 0)) == 5, "distância colorida");

    if (falhas == 0) std::cout << "Testes da letra A: OK\n";
    return falhas == 0 ? 0 : 1;
}
