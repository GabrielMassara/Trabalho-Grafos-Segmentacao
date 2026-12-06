#include <iostream>
#include <ctime>

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>

#include "Grafo.h"
#include "UnionFind.h"
#include "Kruskal.h"

using namespace std;
using namespace cv;

vector<int> segmentarComQuaziFlatZones(Grafo grafo, double lambda) {

    // Inicializa nossa estrutura de Union-Find com a quantidade de vértices que tem no grafo
    UnionFind uf(grafo.numeroVertices);

    // Para cada aresta de grafo.arestas
    for (const Aresta& aresta : grafo.arestas) {
        // Se a aresta tiver um peso menor do que o lambda unimos em um único grupo os dois vértices da aresta
        if(aresta.peso < lambda) {
            uf.unir(aresta.u, aresta.v);
        }
    }

    // Identifica a componente de cada vértice
    vector<int> rotulos(grafo.numeroVertices);

    for(int i=0; i < grafo.numeroVertices; i++) {
        rotulos[i] = uf.find(i);
    }

    return rotulos;

}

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

Grafo construirGrafoColorida(Mat imagem) {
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
            // Lê os valores dos canais BGR
            int azul = pixel[0];
            int verde = pixel[1];
            int vermelho = pixel[2];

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

    return grafo;

}

Grafo construirGrafoEscalaCinza(Mat imagem) {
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

    return grafo;

}

// Recebe o caminho da imagem e um booleano (true = imagem colorida e false = imagem em escala de cinza)
Mat carregarImagem(string caminhoImagem, bool tipo) {
    Mat imagemColorida = imread(caminhoImagem, IMREAD_COLOR);
    Mat imagemEscalaCinza = imread(caminhoImagem, IMREAD_GRAYSCALE);
    
    if (tipo) {
        return imagemColorida;
    }
    return imagemEscalaCinza;
}

int contarDiferentes(vector<int> rotulos) {
    vector<int> encontrados;

    for (int rotulo : rotulos) {
        bool existe = false;
        // Verifica se o elemento já tinha sido encontrado
        for (int encontrado : encontrados) {
            if (rotulo == encontrado) {
                existe = true;
            }
        }
        // Se for a primeira vez sendo encontrado adiciona no vetor dos achados
        if (!existe) {
            encontrados.push_back(rotulo);
        }
    }

    return encontrados.size();
}

int main() {
    string image_path = samples::findFile("images/gatoMeme.jpeg");
    
    // Lê a imagem em colorido e escala de cinza
    Mat imagemColorida = carregarImagem(image_path, true);
    Mat imagemEscalaCinza = carregarImagem(image_path, false);

    // Verifica se conseguimos abrir a imagem
    if(imagemColorida.empty() || imagemEscalaCinza.empty())
    {
        cout << "Could not read the image: " << image_path << endl;
        return 1;
    }

    double lambdaColorido = 10;
    double lambdaEscalaCinza = 5;

    // Exibir as imagens
    imshow("Imagem Original Colorida", imagemColorida);

    // Marca o início do algoritmo. Isso inclui construção do grafo, Kruskal e segmentação
    clock_t inicioColorida = clock();
    Grafo grafoImagemColorida = construirGrafoColorida(imagemColorida);

    // Roda Kruskal para pegar a AGM do grafo grafoImagemColorida
    Grafo agmImagemColorida = kruskal(grafoImagemColorida);
    
    // Segmenta passando a AGM do grafo
    vector<int> rotulosImagemColorida = segmentarComQuaziFlatZones(agmImagemColorida, lambdaColorido);
    // Calcula o tempo gasto em milissegundos
    double tempoColorida = (double)(clock() - inicioColorida) * 1000 / CLOCKS_PER_SEC;

    cout << "--- GRAFO COLORIDO ---" << endl;
    cout << "Quantidade de arestas do grafo original: " << grafoImagemColorida.arestas.size() << endl;
    cout << "Quantidade de vertices do grafo original: " << grafoImagemColorida.numeroVertices << endl;
    cout << "Quantidade de arestas da AGM: " << agmImagemColorida.arestas.size() << endl;
    cout << "Quantidade de vertices da AGM: " << agmImagemColorida.numeroVertices << endl;

    // Verifica quantas regiões diferentes encontramos na imagem colorida
    int qtdRegioesDiferentesColorida = contarDiferentes(rotulosImagemColorida);

    cout << "Quantidade de regioes: " << qtdRegioesDiferentesColorida << endl;
    cout << "Tempo do algoritmo: " << tempoColorida << " ms" << endl;

    // Gera a imagem segmentada
    Mat imagemSegmentada = visualizarRotulos(rotulosImagemColorida, imagemColorida.cols, imagemColorida.rows);
    // Exibe a imagem segmentada
    imshow("Imagem Colorida Segmentada", imagemSegmentada);
    // Salva a imagem segmentada
    imwrite("images/saida/segmentada_colorida.png", imagemSegmentada);

    cout << "+--------------------+" << endl;
    cout << "--- GRAFO EM ESCALA DE CINZA ---" << endl;

    int k = waitKey(0);

    imshow("Imagem Original Escala Cinza", imagemEscalaCinza);

    // Marca o início do algoritmo: construção do grafo, Kruskal e segmentação
    clock_t inicioEscalaCinza = clock();
    Grafo grafoEscalaCinza = construirGrafoEscalaCinza(imagemEscalaCinza);

    // Roda Kruskal para pegar a AGM do grafo grafoEscalaCinza
    Grafo agmImagemEscalaCinza = kruskal(grafoEscalaCinza);

    cout << "Quantidade de arestas do grafo original: " << grafoEscalaCinza.arestas.size() << endl;
    cout << "Quantidade de vertices do grafo original: " << grafoEscalaCinza.numeroVertices << endl;
    cout << "Quantidade de arestas da AGM: " << agmImagemEscalaCinza.arestas.size() << endl;
    cout << "Quantidade de vertices da AGM: " << agmImagemEscalaCinza.numeroVertices << endl;
    
    // Segmenta passando a AGM do grafo
    vector<int> rotulosImagemEscalaCinza = segmentarComQuaziFlatZones(agmImagemEscalaCinza, lambdaEscalaCinza);
    // Calcula o tempo gasto em milissegundos
    double tempoEscalaCinza = (double)(clock() - inicioEscalaCinza) * 1000 / CLOCKS_PER_SEC;
    // Verifica quantas regiões diferentes encontramos na imagem em escala de cinza
    int qtdRegioesDiferentesEscalaCinza = contarDiferentes(rotulosImagemEscalaCinza);
    cout << "Quantidade de regioes: " << qtdRegioesDiferentesEscalaCinza << endl;
    cout << "Tempo do algoritmo: " << tempoEscalaCinza << " ms" << endl;

    // Gera a imagem segmentada
    Mat imagemSegmentadaEscalaCInza = visualizarRotulos(rotulosImagemEscalaCinza, imagemEscalaCinza.cols, imagemEscalaCinza.rows);
    // Exibe a imagem segmentada
    imshow("Imagem Escala Cinza Segmentada", imagemSegmentadaEscalaCInza);
    // Salva a imagem segmentada
    imwrite("images/saida/segmentada_escala_cinza.png", imagemSegmentadaEscalaCInza);

    k = waitKey(0);
}
