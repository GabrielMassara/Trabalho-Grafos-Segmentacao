#ifndef IMAGEM_H
#define IMAGEM_H

#include <string>
#include <vector>

#include <opencv2/core.hpp>

#include "Grafo.h"

using namespace std;
using namespace cv;

// Funções comuns para transformar uma imagem em grafo e visualizar o resultado.
// Compartilha essas funções entre as letras A e C, seguindo a base da letra B.

// Recebe os dois pixels coloridos e devolve a distância euclidiana entre as cores BGR
double calcularPesoColorido(Vec3b u, Vec3b v);

// Recebe os dois pixels em escala de cinza e devolve a diferença absoluta de intensidade
double calcularPesoEscalaCinza(uchar u, uchar v);

// Cada pixel da imagem é um vértice do grafo. Devolve o ID do vértice da linha/coluna
int calcularIdVertice(int linha, int qtdColunas, int coluna);

// Por padrão usa vizinhança 4; true acrescenta as diagonais (vizinhança 8).
// Constrói o grafo de uma imagem colorida
Grafo construirGrafoColorida(Mat imagem, bool vizinhancaOito = false);

// Constrói o grafo de uma imagem em escala de cinza com a mesma opção.
Grafo construirGrafoEscalaCinza(Mat imagem, bool vizinhancaOito = false);

// Recebe o caminho da imagem e um booleano (true = imagem colorida e false = imagem em escala de cinza)
Mat carregarImagem(string caminhoImagem, bool tipo);

// Pinta cada região (rótulo) com uma cor aleatória
Mat visualizarRotulos(vector<int> rotulos, int largura, int altura);

// Versão determinística, usada para comparar os resultados da letra A.
Mat visualizarRotulosDeterministicos(const vector<int>& rotulos, int largura, int altura);

// Conta quantos rótulos diferentes existem (quantidade de regiões)
int contarDiferentes(vector<int> rotulos);

#endif
