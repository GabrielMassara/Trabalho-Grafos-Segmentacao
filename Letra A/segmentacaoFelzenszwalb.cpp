#include <iostream>
#include <vector>
#include <cmath>

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>

#include "../Utilitarios/Grafo.h"

using namespace std;
using namespace cv;

// Converte a posição (linha, coluna) de. um pixel em um indentificador único de vértice
int calcularIdVertice(int linha, int quantidadeColunas, int coluna){
    return linha * quantidadeColunas + coluna;
}

// Calcula o peso da aresta entre dois pixels em escala de cinza
double calcularPesoEscalaCinza(uchar pixelA, uchar pixelB){
    int diferenca = static_cast<int>(pixelA) - static_cast<int>(pixelB);

    return abs(diferenca);
}

// Recebe o caminho da imagem e um boolean (true = imagem colorida e false = imagem escalas de cinza)
Mat carregarImagem(string caminhoImagem, bool tipo){
    Mat imagemColorida = imread(caminhoImagem, IMREAD_COLOR);
    Mat imagemEscalaCinza = imread(caminhoImagem, IMREAD_GRAYSCALE);

    if (tipo){
        return imagemColorida:
    }

    return imagemEscalaCinza;
}

Grafo construirGrafoEscalaCinza(Mat imagem){
    int colunas = imagem.cols;
    int linhas = imagem.rows;

    int qtdVertices = linhas * colunas;

    Grafo grafo;

    grafo.numeroVertices = qtdVertices;

    // Percorre todas as linhas da imagem
    for(int linha = 0; linha < linhas; linha++){
        // Percorre todas as colunas da imagem
        for(int coluna = 0; coluna < colunas; coluna ++){
            // Le o valor do pixel atual
            // Usamos uchar pois o opencv em imagem em escala de cinza possui apenas 1 canal (0, 255) 
            int pixel = imagem.at<uchar>(linha, coluna);
            
            // Converte a posição do pixel atual em um identificador de vértice ( pixel = vertice )
            const int idVerticeAtual = calcularIdVertice(linha, colunas, coluna);

            // Verificamos se existe um vertice à direita do pixel analisado
            if(coluna + 1 < colunas){
                
                // Guarda o pixel que esta a direita do pixel analisado
                int pixelDaDireita = imagem.at<uchar>(linha, coluna + 1);

                // Converte a posição do pixel atual em um identificador de vértice ( pixel = vertice )
                const int idVerticeDireita = calcularIdVertice(linha, colunas, coluna + 1);\

                // Calcula o peso da aresta
                double pesoAresta = calcularPesoEscalaCinza(pixel, pixelDaDireita);

                // Adiciona a aresta encontrada no grafo
                grafo.arestas.push_back({idVerticeAtual, idVerticeDireita, pesoAresta});
            }

            // Verificamos se existe um vertice abaixo do pixel analisado
            if(linha + 1 < linhas){

                // 
                int pixelDeBaixo = imagem.at<uchar>(linha + 1, coluna);
                int idVerticeAbaixo = calcularIdVertice(linha + 1, colunas, coluna);
                double pesoAresta = calcularPesoEscalaCinza(pixel, pixelDeBaixo);
                grafo.arestas.push_back({
                    idVerticeAtual,
                    idVerticeAbaixo,
                    pesoAresta
                });
            }
        }
    }
}

int main () {

    string image_path = samples::findFile("images/minhaImagem.jpg");
    
    Mat imagmColorida = carregarImagem(image_path, true);
    Mat imagmEscalaCinza = carregarImagem(image_path, false);

    if (imagemColorida.empty() || imagemEscalaCinza.empty()){
        cout << "Could not read the image: "
            << image_path
            << endl;

        return 1;
    }

    cout << "Largura da imagem: "
         << imagemColorida.cols
         << endl;

    cout << "Altura da imagem: "
         << imagemColorida.rows
         << endl;
         
    cout << "Canais da imagem colorida: "
     << imagemColorida.channels()
     << endl;

    cout << "Canais da imagem em escala de cinza: "
         << imagemEscalaCinza.channels()
         << endl;

    int idVertice = calcularIdVertice(
        1,
        imagemEscalaCinza.cols,
        1
    );

    cout << "ID do pixel da linha 1 e coluna 1: "
         << idVertice
         << endl;

    uchar primeiroPixel =
        imagemEscalaCinza.at<uchar>(0, 0);

    uchar pixelDaDireita =
        imagemEscalaCinza.at<uchar>(0, 1);

    double peso = calcularPesoEscalaCinza(
        primeiroPixel,
        pixelDaDireita
    );

    cout << "Valor do primeiro pixel: "
         << static_cast<int>(primeiroPixel)
         << endl;

    cout << "Valor do pixel da direita: "
         << static_cast<int>(pixelDaDireita)
         << endl;

    cout << "Peso entre os dois pixels: "
         << peso
         << endl;

    imshow(
        "Imagem Original Colorida",
        imagemColorida
    );

    imshow(
        "Imagem Original Escala Cinza",
        imagemEscalaCinza
    );

    waitKey(0);

    return 0;
}

