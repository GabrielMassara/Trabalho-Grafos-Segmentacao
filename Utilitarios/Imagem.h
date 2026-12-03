#ifndef IMAGEM_H
#define IMAGEM_H

#include <string>
#include <vector>

#include <opencv2/core.hpp>

#include "Grafo.h"

using namespace std;
using namespace cv;

// Funcoes comuns para transformar uma imagem em grafo e visualizar o resultado.
// Sao as mesmas funcoes usadas na Letra B, agora compartilhadas para todas as letras.

// recebe os dois pixels coloridos e devolve a distancia euclidiana entre as cores BGR
double calcularPesoColorido(Vec3b u, Vec3b v);

// recebe os dois pixels em escala de cinza e devolve a diferenca absoluta de intensidade
double calcularPesoEscalaCinza(uchar u, uchar v);

// cada pixel da imagem e um vertice do grafo. Devolve o ID do vertice da linha/coluna
int calcularIdVertice(int linha, int qtdColunas, int coluna);

// constroi o grafo (vizinhanca-4) de uma imagem colorida
Grafo construirGrafoColorida(Mat imagem);

// constroi o grafo (vizinhanca-4) de uma imagem em escala de cinza
Grafo construirGrafoEscalaCinza(Mat imagem);

// recebe o caminho da imagem e um boolean (true = imagem colorida e false = imagem escalas de cinza)
Mat carregarImagem(string caminhoImagem, bool tipo);

// pinta cada regiao (rotulo) com uma cor aleatoria
Mat visualizarRotulos(vector<int> rotulos, int largura, int altura);

// conta quantos rotulos diferentes existem (quantidade de regioes)
int contarDiferentes(vector<int> rotulos);

#endif
