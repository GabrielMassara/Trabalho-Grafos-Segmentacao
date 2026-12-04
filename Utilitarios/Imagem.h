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

// Por padrão usa vizinhança 4; true acrescenta as diagonais (vizinhança 8).
// Constrói o grafo de uma imagem colorida
Grafo construirGrafoColorida(Mat imagem, bool vizinhancaOito = false);

// Constrói o grafo de uma imagem em escala de cinza com a mesma opção.
Grafo construirGrafoEscalaCinza(Mat imagem, bool vizinhancaOito = false);

// recebe o caminho da imagem e um boolean (true = imagem colorida e false = imagem escalas de cinza)
Mat carregarImagem(string caminhoImagem, bool tipo);

// pinta cada regiao (rotulo) com uma cor aleatoria
Mat visualizarRotulos(vector<int> rotulos, int largura, int altura);

// Versão determinística, usada para comparar os resultados da letra A.
Mat visualizarRotulosDeterministicos(const vector<int>& rotulos, int largura, int altura);

// conta quantos rotulos diferentes existem (quantidade de regioes)
int contarDiferentes(vector<int> rotulos);

#endif
