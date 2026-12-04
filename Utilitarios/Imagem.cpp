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

// recebe os dois pixels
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

    // Vetor que armazena as cores associadas aos rotulos
    vector<Vec3b> cores(rotulos.size());

    // Gera cores aleatorias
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

            // verifica qual o rotulo dquele vertice
            int rotulo = rotulos[vertice];

            // define a cor daquele pixel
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

    // percorre todas as colunas
    for(int coluna=0; coluna < colunas; coluna++) {
        for(int linha = 0; linha < linhas; linha++) {
            // pega o pixel na coordenada analisada
            Vec3b pixel = imagem.at<Vec3b>(linha, coluna);

            // cada pixel da imagem é um v do grafo. Aqui criamos um ID para o vertice atual
            const int idVertice = calcularIdVertice(linha, imagem.cols, coluna);

            // vamos verificar se tem um vertice a direita do pixel analisado
            if(coluna + 1 < colunas) {

                // pega o pixel que esta a direita do pixel analisado
                Vec3b pixelDaDireita = imagem.at<Vec3b>(linha, (coluna+1));

                // calcula o peso da aresta
                double pesoAresta = calcularPesoColorido(pixel, pixelDaDireita);

                // cada pixel da imagem é um v do grafo. Aqui criamos um ID para o vertice da direita
                const int idVerticeDireita = calcularIdVertice(linha, imagem.cols, (coluna+1));

                // adiciona a aresta encontrada no grafo
                grafo.arestas.push_back({idVertice, idVerticeDireita, pesoAresta});

            }

            // vamos verificar se tem um vertice abaixo do pixel analisado
            if(linha + 1 < linhas) {

                // pega o pixel que esta abaixo do pixel analisado
                Vec3b pixelDeBaixo = imagem.at<Vec3b>((linha+1), coluna);

                // calcula o peso da aresta
                double pesoAresta = calcularPesoColorido(pixel, pixelDeBaixo);

                // cada pixel da imagem é um v do grafo. Aqui criamos um ID para o vertice de baixo
                const int idVerticeAbaixo = calcularIdVertice((linha+1), imagem.cols, coluna);

                // adiciona a aresta encontrada no grafo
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

    // percorre todas as colunas
    for(int coluna=0; coluna < colunas; coluna++) {
        for(int linha = 0; linha < linhas; linha++) {
            // pega o pixel na coordenada analisada
            // usamos uchar pois o opencv em imagem em escala de cinza possui apenas 1 canal (0, 255)
            int pixel = imagem.at<uchar>(linha, coluna);

            // cada pixel da imagem é um v do grafo. Aqui criamos um ID para o vertice atual
            const int idVertice = calcularIdVertice(linha, imagem.cols, coluna);

            // vamos verificar se tem um vertice a direita do pixel analisado
            if(coluna + 1 < colunas) {

                // pega o pixel que esta a direita do pixel analisado
                int pixelDaDireita = imagem.at<uchar>(linha, (coluna+1));

                // calcula o peso da aresta
                double pesoAresta = calcularPesoEscalaCinza(pixel, pixelDaDireita);

                // cada pixel da imagem é um v do grafo. Aqui criamos um ID para o vertice da direita
                const int idVerticeDireita = calcularIdVertice(linha, imagem.cols, (coluna+1));

                // adiciona a aresta encontrada no grafo
                grafo.arestas.push_back({idVertice, idVerticeDireita, pesoAresta});

            }

            // vamos verificar se tem um vertice abaixo do pixel analisado
            if(linha + 1 < linhas) {

                // pega o pixel que esta abaixo do pixel analisado
                int pixelDeBaixo = imagem.at<uchar>((linha+1), coluna);

                // calcula o peso da aresta
                double pesoAresta = calcularPesoEscalaCinza(pixel, pixelDeBaixo);

                // cada pixel da imagem é um v do grafo. Aqui criamos um ID para o vertice de baixo
                const int idVerticeAbaixo = calcularIdVertice((linha+1), imagem.cols, coluna);

                // adiciona a aresta encontrada no grafo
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

// recebe o caminho da imagem e um boolean (true = imagem colorida e false = imagem escalas de cinza)
Mat carregarImagem(string caminhoImagem, bool tipo) {
    if (tipo) {
        return imread(caminhoImagem, IMREAD_COLOR);
    }
    return imread(caminhoImagem, IMREAD_GRAYSCALE);
}

int contarDiferentes(vector<int> rotulos) {
    // o unordered_set guarda cada rotulo uma unica vez, entao o tamanho dele e a quantidade de rotulos diferentes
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
