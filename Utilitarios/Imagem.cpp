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
    // Calcula a distância euclidiana entre as cores BGR: raiz quadrada da soma dos quadrados das diferenças de cada canal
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

    // Vetor que armazena as cores associadas aos rótulos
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

            // Verifica qual o rótulo daquele vértice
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
            // Pega o pixel na coordenada analisada
            Vec3b pixel = imagem.at<Vec3b>(linha, coluna);

            // Cada pixel da imagem é um vértice do grafo. Aqui criamos um ID para o vértice atual
            const int idVertice = calcularIdVertice(linha, imagem.cols, coluna);

            // Vamos verificar se tem um vértice à direita do pixel analisado
            if(coluna + 1 < colunas) {

                // Pega o pixel que está à direita do pixel analisado
                Vec3b pixelDaDireita = imagem.at<Vec3b>(linha, (coluna+1));

                // Calcula o peso da aresta
                double pesoAresta = calcularPesoColorido(pixel, pixelDaDireita);

                // Cada pixel da imagem é um vértice do grafo. Aqui criamos um ID para o vértice da direita
                const int idVerticeDireita = calcularIdVertice(linha, imagem.cols, (coluna+1));

                // Adiciona a aresta encontrada no grafo
                grafo.arestas.push_back({idVertice, idVerticeDireita, pesoAresta});

            }

            // Vamos verificar se tem um vértice abaixo do pixel analisado
            if(linha + 1 < linhas) {

                // Pega o pixel que está abaixo do pixel analisado
                Vec3b pixelDeBaixo = imagem.at<Vec3b>((linha+1), coluna);

                // Calcula o peso da aresta
                double pesoAresta = calcularPesoColorido(pixel, pixelDeBaixo);

                // Cada pixel da imagem é um vértice do grafo. Aqui criamos um ID para o vértice de baixo
                const int idVerticeAbaixo = calcularIdVertice((linha+1), imagem.cols, coluna);

                // Adiciona a aresta encontrada no grafo
                grafo.arestas.push_back({idVertice, idVerticeAbaixo, pesoAresta});

            }
        }
    }

    // As arestas horizontais e verticais acima continuam iguais para as
    // letras B e C. As duas diagonais completam a vizinhança 8 da letra A.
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
            // Pega o pixel na coordenada analisada
            // Usamos uchar pois a imagem em escala de cinza no OpenCV possui apenas um canal, com intensidades de 0 a 255
            int pixel = imagem.at<uchar>(linha, coluna);

            // Cada pixel da imagem é um vértice do grafo. Aqui criamos um ID para o vértice atual
            const int idVertice = calcularIdVertice(linha, imagem.cols, coluna);

            // Vamos verificar se tem um vértice à direita do pixel analisado
            if(coluna + 1 < colunas) {

                // Pega o pixel que está à direita do pixel analisado
                int pixelDaDireita = imagem.at<uchar>(linha, (coluna+1));

                // Calcula o peso da aresta
                double pesoAresta = calcularPesoEscalaCinza(pixel, pixelDaDireita);

                // Cada pixel da imagem é um vértice do grafo. Aqui criamos um ID para o vértice da direita
                const int idVerticeDireita = calcularIdVertice(linha, imagem.cols, (coluna+1));

                // Adiciona a aresta encontrada no grafo
                grafo.arestas.push_back({idVertice, idVerticeDireita, pesoAresta});

            }

            // Vamos verificar se tem um vértice abaixo do pixel analisado
            if(linha + 1 < linhas) {

                // Pega o pixel que está abaixo do pixel analisado
                int pixelDeBaixo = imagem.at<uchar>((linha+1), coluna);

                // Calcula o peso da aresta
                double pesoAresta = calcularPesoEscalaCinza(pixel, pixelDeBaixo);

                // Cada pixel da imagem é um vértice do grafo. Aqui criamos um ID para o vértice de baixo
                const int idVerticeAbaixo = calcularIdVertice((linha+1), imagem.cols, coluna);

                // Adiciona a aresta encontrada no grafo
                grafo.arestas.push_back({idVertice, idVerticeAbaixo, pesoAresta});

            }
        }
    }

    // As arestas horizontais e verticais acima continuam iguais para as
    // letras B e C. As duas diagonais completam a vizinhança 8 da letra A.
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

// Recebe o caminho da imagem e um booleano (true = imagem colorida e false = imagem em escala de cinza)
Mat carregarImagem(string caminhoImagem, bool tipo) {
    if (tipo) {
        return imread(caminhoImagem, IMREAD_COLOR);
    }
    return imread(caminhoImagem, IMREAD_GRAYSCALE);
}

int contarDiferentes(vector<int> rotulos) {
    // O unordered_set guarda cada rótulo uma única vez, então o tamanho dele é a quantidade de rótulos diferentes
    unordered_set<int> encontrados(rotulos.begin(), rotulos.end());

    return encontrados.size();
}

Mat visualizarRotulosDeterministicos(const vector<int>& rotulos, int largura, int altura) {
    Mat imagemSegmentada(altura, largura, CV_8UC3);

    for (int linha = 0; linha < altura; linha++) {
        for (int coluna = 0; coluna < largura; coluna++) {
            int rotulo = rotulos[calcularIdVertice(linha, largura, coluna)];
            // A multiplicação ímpar permuta os 24 bits, sem repetir cores
            // para os rótulos possíveis em imagens de até 2^24 pixels.
            unsigned int cor = (static_cast<unsigned int>(rotulo) * 2654435761u) & 0xffffffu;
            imagemSegmentada.at<Vec3b>(linha, coluna) = Vec3b(cor & 255, (cor >> 8) & 255, (cor >> 16) & 255);
        }
    }
    return imagemSegmentada;
}
