#include <iostream>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <unordered_set>

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>

#include "Grafo.h"

#include "Imagem.h"

using namespace std;
using namespace cv;

// Recebe os dois pixels
double calcularPesoColorido(Vec3b u, Vec3b v) {
    // Calcula a distância entre as cores dos dois pixels em BGR
    return sqrt(
        pow(u[0] - v[0], 2) +
        pow(u[1] - v[1], 2) +
        pow(u[2] - v[2], 2)
    );
}

double calcularPesoEscalaCinza(uchar u, uchar v) {
    return abs(u - v);
}

int calcularIdVertice(int linha, int qtdColunas, int coluna) {
    return linha * qtdColunas + coluna;
}

Mat visualizarRotulos(vector<int> rotulos, int largura, int altura) {

    // Cria uma imagem vazia
    Mat imagemSegmentada(altura, largura, CV_8UC3);

    // Guarda a cor de cada rótulo
    vector<Vec3b> cores(rotulos.size());

    // Gera cores aleatórias
    for (int i = 0; i < rotulos.size(); i++) {
        cores[i] = Vec3b(
            rand() % 256,
            rand() % 256,
            rand() % 256
        );
    }

    // Percorre todos os pixels
    for (int linha = 0; linha < altura; linha++) {
        for (int coluna = 0; coluna < largura; coluna++) {

            int vertice = calcularIdVertice(linha, largura, coluna);

            // Consulta o rótulo daquele vértice
            int rotulo = rotulos[vertice];

            // Define a cor daquele pixel
            imagemSegmentada.at<Vec3b>(linha, coluna) = cores[rotulo];
        }
    }

    return imagemSegmentada;
}

Grafo construirGrafoColorida(Mat imagem, bool vizinhancaOito) {
    int colunas = imagem.cols;
    int linhas = imagem.rows;

    int qtdVertices = colunas * linhas;

    Grafo grafo;
    grafo.numeroVertices = qtdVertices;

    // Percorre todas as colunas
    for(int coluna=0; coluna < colunas; coluna++) {
        for(int linha = 0; linha < linhas; linha++) {
            // Lê o pixel na posição atual
            Vec3b pixel = imagem.at<Vec3b>(linha, coluna);

            // Calcula o número que representa o pixel atual no grafo
            const int idVertice = calcularIdVertice(linha, imagem.cols, coluna);

            // Verifica se existe um pixel à direita
            if(coluna + 1 < colunas) {

                // Lê o pixel à direita
                Vec3b pixelDaDireita = imagem.at<Vec3b>(linha, (coluna+1));

                // Calcula o peso da aresta
                double pesoAresta = calcularPesoColorido(pixel, pixelDaDireita);

                // Calcula o número que representa o pixel à direita no grafo
                const int idVerticeDireita = calcularIdVertice(linha, imagem.cols, (coluna+1));

                // Adiciona a aresta ao grafo
                grafo.arestas.push_back({idVertice, idVerticeDireita, pesoAresta});

            }

            // Verifica se existe um pixel abaixo
            if(linha + 1 < linhas) {

                // Lê o pixel abaixo
                Vec3b pixelDeBaixo = imagem.at<Vec3b>((linha+1), coluna);

                // Calcula o peso da aresta
                double pesoAresta = calcularPesoColorido(pixel, pixelDeBaixo);

                // Calcula o número que representa o pixel abaixo no grafo
                const int idVerticeAbaixo = calcularIdVertice((linha+1), imagem.cols, coluna);

                // Adiciona a aresta ao grafo
                grafo.arestas.push_back({idVertice, idVerticeAbaixo, pesoAresta});

            }
        }
    }

    // Mantém as arestas horizontais e verticais usadas pelas letras B e C.
    // As diagonais completam os oito vizinhos usados na letra A.
    if (vizinhancaOito) {
        for (int linha = 0; linha + 1 < linhas; linha++) {
            for (int coluna = 0; coluna < colunas; coluna++) {
                int origem = calcularIdVertice(linha, colunas, coluna);
                for (int deslocamento : {-1, 1}) {
                    int colunaVizinha = coluna + deslocamento;
                    if (colunaVizinha < 0 || colunaVizinha >= colunas) continue;
                    int destino = calcularIdVertice(linha + 1, colunas, colunaVizinha);
                    double peso = calcularPesoColorido(imagem.at<Vec3b>(linha, coluna),
                                                       imagem.at<Vec3b>(linha + 1, colunaVizinha));
                    grafo.arestas.push_back({origem, destino, peso});
                }
            }
        }
    }

    return grafo;

}

Grafo construirGrafoEscalaCinza(Mat imagem, bool vizinhancaOito) {
    int colunas = imagem.cols;
    int linhas = imagem.rows;

    int qtdVertices = colunas * linhas;

    Grafo grafo;
    grafo.numeroVertices = qtdVertices;

    // Percorre todas as colunas
    for(int coluna=0; coluna < colunas; coluna++) {
        for(int linha = 0; linha < linhas; linha++) {
            // Lê o pixel na posição atual
            // Usa uchar para ler a intensidade do pixel em cinza, de 0 a 255
            int pixel = imagem.at<uchar>(linha, coluna);

            // Calcula o número que representa o pixel atual no grafo
            const int idVertice = calcularIdVertice(linha, imagem.cols, coluna);

            // Verifica se existe um pixel à direita
            if(coluna + 1 < colunas) {

                // Lê o pixel à direita
                int pixelDaDireita = imagem.at<uchar>(linha, (coluna+1));

                // Calcula o peso da aresta
                double pesoAresta = calcularPesoEscalaCinza(pixel, pixelDaDireita);

                // Calcula o número que representa o pixel à direita no grafo
                const int idVerticeDireita = calcularIdVertice(linha, imagem.cols, (coluna+1));

                // Adiciona a aresta ao grafo
                grafo.arestas.push_back({idVertice, idVerticeDireita, pesoAresta});

            }

            // Verifica se existe um pixel abaixo
            if(linha + 1 < linhas) {

                // Lê o pixel abaixo
                int pixelDeBaixo = imagem.at<uchar>((linha+1), coluna);

                // Calcula o peso da aresta
                double pesoAresta = calcularPesoEscalaCinza(pixel, pixelDeBaixo);

                // Calcula o número que representa o pixel abaixo no grafo
                const int idVerticeAbaixo = calcularIdVertice((linha+1), imagem.cols, coluna);

                // Adiciona a aresta ao grafo
                grafo.arestas.push_back({idVertice, idVerticeAbaixo, pesoAresta});

            }
        }
    }

    // Mantém as arestas horizontais e verticais usadas pelas letras B e C.
    // As diagonais completam os oito vizinhos usados na letra A.
    if (vizinhancaOito) {
        for (int linha = 0; linha + 1 < linhas; linha++) {
            for (int coluna = 0; coluna < colunas; coluna++) {
                int origem = calcularIdVertice(linha, colunas, coluna);
                for (int deslocamento : {-1, 1}) {
                    int colunaVizinha = coluna + deslocamento;
                    if (colunaVizinha < 0 || colunaVizinha >= colunas) continue;
                    int destino = calcularIdVertice(linha + 1, colunas, colunaVizinha);
                    double peso = calcularPesoEscalaCinza(imagem.at<uchar>(linha, coluna),
                                                         imagem.at<uchar>(linha + 1, colunaVizinha));
                    grafo.arestas.push_back({origem, destino, peso});
                }
            }
        }
    }

    return grafo;

}

// Carrega a imagem do caminho informado (true para colorida, false para cinza)
Mat carregarImagem(string caminhoImagem, bool tipo) {
    if (tipo) {
        return imread(caminhoImagem, IMREAD_COLOR);
    }
    return imread(caminhoImagem, IMREAD_GRAYSCALE);
}

int contarDiferentes(vector<int> rotulos) {
    // Guarda cada rótulo uma única vez para contar as regiões
    unordered_set<int> encontrados(rotulos.begin(), rotulos.end());

    return encontrados.size();
}

Mat visualizarRotulosDeterministicos(const vector<int>& rotulos, int largura, int altura) {
    Mat imagemSegmentada(altura, largura, CV_8UC3);

    for (int linha = 0; linha < altura; linha++) {
        for (int coluna = 0; coluna < largura; coluna++) {
            int rotulo = rotulos[calcularIdVertice(linha, largura, coluna)];
            // A multiplicação por um número ímpar evita repetir cores
            // para os rótulos de imagens com até 2^24 pixels.
            unsigned int cor = (static_cast<unsigned int>(rotulo) * 2654435761u) & 0xffffffu;
            imagemSegmentada.at<Vec3b>(linha, coluna) = Vec3b(cor & 255, (cor >> 8) & 255, (cor >> 16) & 255);
        }
    }
    return imagemSegmentada;
}
