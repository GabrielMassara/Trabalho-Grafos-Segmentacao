#ifndef IMAGEM_H
#define IMAGEM_H

#include <string>
#include <vector>

#include <opencv2/core.hpp>

#include "Grafo.h"

using namespace std;
using namespace cv;

// Funções para transformar uma imagem em grafo e mostrar o resultado.
// Compartilha essas funções entre as letras A e C, seguindo a base da letra B.

// Calcula a distância entre as cores dos dois pixels em BGR
double calcularPesoColorido(Vec3b u, Vec3b v);

// Calcula a diferença absoluta entre as intensidades dos dois pixels em cinza
double calcularPesoEscalaCinza(uchar u, uchar v);

// Calcula o número que representa o pixel da linha e coluna no grafo
int calcularIdVertice(int linha, int qtdColunas, int coluna);

// Usa quatro vizinhos por padrão; true inclui as diagonais, totalizando oito
// Constrói o grafo de uma imagem colorida
Grafo construirGrafoColorida(Mat imagem, bool vizinhancaOito = false);

// Constrói o grafo de uma imagem em cinza com a mesma opção de vizinhos
Grafo construirGrafoEscalaCinza(Mat imagem, bool vizinhancaOito = false);

// Carrega a imagem do caminho informado (true para colorida, false para cinza)
Mat carregarImagem(string caminhoImagem, bool tipo);

// Pinta cada região com uma cor aleatória
Mat visualizarRotulos(vector<int> rotulos, int largura, int altura);

// Usa sempre a mesma cor para cada rótulo, facilitando a comparação na letra A
Mat visualizarRotulosDeterministicos(const vector<int>& rotulos, int largura, int altura);

// Conta os rótulos diferentes para obter a quantidade de regiões
int contarDiferentes(vector<int> rotulos);

#endif
