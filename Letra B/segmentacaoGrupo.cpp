// como rodar: letraB imagem lambdaColorido lambdaEscalaCinza media|aleatoria
// todos os parametros sao opcionais

#include <iostream>
#include <ctime>
#include <string>

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>

#include "Grafo.h"
#include "UnionFind.h"
#include "Kruskal.h"
#include "CorMedia.h"

using namespace std;
using namespace cv;

// true: pinta cada regiao com a cor media dos pixels dela
// false: pinta cada regiao com uma cor aleatoria
bool usarCorMedia = true;

vector<int> segmentarComQuaziFlatZones(Grafo grafo, double lambda) {

    // inicializa nossa estrutura de union find com a quantidade de vertices que tem no grafo
    UnionFind uf(grafo.numeroVertices);

    // para cada aresta de G.arestas
    for (const Aresta& aresta : grafo.arestas) {
        // se a aresta tiver um peso menor do que o lambda unimos em um unico grupo os dois vertices da aresta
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

Grafo construirGrafoColorida(Mat imagem) {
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
            // pega os valores RGB dele
            int azul = pixel[0];
            int verde = pixel[1];
            int vermelho = pixel[2];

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

    return grafo;

}

Grafo construirGrafoEscalaCinza(Mat imagem) {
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

    return grafo;

}

// recebe o caminho da imagem e um boolean (true = imagem colorida e false = imagem escalas de cinza)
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
        // verifica se o elemento ja tinha sido encontrado
        for (int encontrado : encontrados) {
            if (rotulo == encontrado) {
                existe = true;
            }
        }
        // se for a primeira vez sendo encontrado adiciona no vetor dos achados
        if (!existe) {
            encontrados.push_back(rotulo);
        }
    }

    return encontrados.size();
}

int main(int argc, char** argv) {
    // parametros que podem ser alterados pela linha de comando e se nao forem passadosusa o padrao
    string caminhoImagem = argc > 1 ? argv[1] : "images/gatoMeme.jpeg";
    double lambdaColorido = argc > 2 ? stod(argv[2]) : 10;
    double lambdaEscalaCinza = argc > 3 ? stod(argv[3]) : 5;
    // "aleatoria" pinta cada regiao com uma cor aleatoria.se for qualquer outro valor usa a cor media
    if (argc > 4) usarCorMedia = string(argv[4]) != "aleatoria";

    string image_path = samples::findFile(caminhoImagem);
    
    // le a imagem em colorido e escala de cinza
    Mat imagemColorida = carregarImagem(image_path, true);
    Mat imagemEscalaCinza = carregarImagem(image_path, false);

    // verifica se conseguimos abrir a imagem
    if(imagemColorida.empty() || imagemEscalaCinza.empty())
    {
        cout << "Could not read the image: " << image_path << endl;
        return 1;
    }

    // exibir as imagens
    imshow("Imagem Original Colorida", imagemColorida);

    // marca o inicio do algoritmo. isso inclui construcao do grafo, Kruskal e segmentacao
    clock_t inicioColorida = clock();
    Grafo grafoImagemColorida = construirGrafoColorida(imagemColorida);

    // roda kruskal para pegar a AGM do grafo grafoImagemColorida
    Grafo agmImagemColorida = kruskal(grafoImagemColorida);
    
    // segmenta passando a AGM do grafo
    vector<int> rotulosImagemColorida = segmentarComQuaziFlatZones(agmImagemColorida, lambdaColorido);
    // calcula o tempo gasto em milissegundos
    double tempoColorida = (double)(clock() - inicioColorida) * 1000 / CLOCKS_PER_SEC;

    cout << "--- GRAFO COLORIDO ---" << endl;
    cout << "Quantidade de arestas do grafo original: " << grafoImagemColorida.arestas.size() << endl;
    cout << "Quantidade de vertices do grafo original: " << grafoImagemColorida.numeroVertices << endl;
    cout << "Quantidade de arestas da AGM: " << agmImagemColorida.arestas.size() << endl;
    cout << "Quantidade de vertices da AGM: " << agmImagemColorida.numeroVertices << endl;

    // verifica quantas regioes diferentes encontramos na imagem colorida
    int qtdRegioesDiferentesColorida = contarDiferentes(rotulosImagemColorida);

    cout << "Quantidade de regioes: " << qtdRegioesDiferentesColorida << endl;
    cout << "Tempo do algoritmo: " << tempoColorida << " ms" << endl;

    // Gera a imagem segmentada
    Mat imagemSegmentada = visualizarRotulos(rotulosImagemColorida, imagemColorida.cols, imagemColorida.rows);
    if (usarCorMedia) {
        imagemSegmentada = visualizarCorMedia(imagemColorida, rotulosImagemColorida);
    }
    // Exibe a imagem segmentada
    imshow("Imagem Colorida Segmentada", imagemSegmentada);
    // Salva a imagem segmentada
    imwrite("images/saida/segmentada_colorida.png", imagemSegmentada);

    cout << "+--------------------+" << endl;
    cout << "--- GRAFO EM ESCALA DE CINZA ---" << endl;

    int k = waitKey(0);

    imshow("Imagem Original Escala Cinza", imagemEscalaCinza);

    // marca o inicio do algoritmo construcao do grafo, Kruskal e segmentacao
    clock_t inicioEscalaCinza = clock();
    Grafo grafoEscalaCinza = construirGrafoEscalaCinza(imagemEscalaCinza);

    // roda kruskal para pegar a AGM do grafo grafoEscalaCinza
    Grafo agmImagemEscalaCinza = kruskal(grafoEscalaCinza);

    cout << "Quantidade de arestas do grafo original: " << grafoEscalaCinza.arestas.size() << endl;
    cout << "Quantidade de vertices do grafo original: " << grafoEscalaCinza.numeroVertices << endl;
    cout << "Quantidade de arestas da AGM: " << agmImagemEscalaCinza.arestas.size() << endl;
    cout << "Quantidade de vertices da AGM: " << agmImagemEscalaCinza.numeroVertices << endl;
    
    // segmenta passando a AGM do grafo
    vector<int> rotulosImagemEscalaCinza = segmentarComQuaziFlatZones(agmImagemEscalaCinza, lambdaEscalaCinza);
    // calcula o tempo gasto em milissegundos
    double tempoEscalaCinza = (double)(clock() - inicioEscalaCinza) * 1000 / CLOCKS_PER_SEC;
    // verifica quantas regioes diferentes encontramos na imagem colorida
    int qtdRegioesDiferentesEscalaCinza = contarDiferentes(rotulosImagemEscalaCinza);
    cout << "Quantidade de regioes: " << qtdRegioesDiferentesEscalaCinza << endl;
    cout << "Tempo do algoritmo: " << tempoEscalaCinza << " ms" << endl;

    // Gera a imagem segmentada
    Mat imagemSegmentadaEscalaCInza = visualizarRotulos(rotulosImagemEscalaCinza, imagemEscalaCinza.cols, imagemEscalaCinza.rows);
    if (usarCorMedia) {
        imagemSegmentadaEscalaCInza = visualizarCorMedia(imagemEscalaCinza, rotulosImagemEscalaCinza);
    }
    // Exibe a imagem segmentada
    imshow("Imagem Escala Cinza Segmentada", imagemSegmentadaEscalaCInza);
    // Salva a imagem segmentada
    imwrite("images/saida/segmentada_escala_cinza.png", imagemSegmentadaEscalaCInza);

    k = waitKey(0);
}