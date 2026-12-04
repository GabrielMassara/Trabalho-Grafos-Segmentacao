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

    // Inicializa o Union-Find com a quantidade de vértices do grafo
    UnionFind uf(grafo.numeroVertices);

    // Percorre as arestas do grafo
    for (const Aresta& aresta : grafo.arestas) {
        // Junta os dois grupos quando o peso da aresta é menor que lambda
        if(aresta.peso < lambda) {
            uf.unir(aresta.u, aresta.v);
        }
    }

    // Identifica o grupo de cada vértice
    vector<int> rotulos(grafo.numeroVertices);

    for(int i=0; i < grafo.numeroVertices; i++) {
        rotulos[i] = uf.find(i);
    }

    return rotulos;

}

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

Grafo construirGrafoColorida(Mat imagem) {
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
            // Lê os valores dos canais BGR
            int azul = pixel[0];
            int verde = pixel[1];
            int vermelho = pixel[2];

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

    return grafo;

}

// Carrega a imagem do caminho informado (true para colorida, false para cinza)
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
        // Verifica se o rótulo já foi encontrado
        for (int encontrado : encontrados) {
            if (rotulo == encontrado) {
                existe = true;
            }
        }
        // Guarda o rótulo quando aparece pela primeira vez
        if (!existe) {
            encontrados.push_back(rotulo);
        }
    }

    return encontrados.size();
}

int main() {
    string image_path = samples::findFile("images/gatoMeme.jpeg");
    
    // Carrega a imagem colorida e em escala de cinza
    Mat imagemColorida = carregarImagem(image_path, true);
    Mat imagemEscalaCinza = carregarImagem(image_path, false);

    // Verifica se a imagem foi carregada
    if(imagemColorida.empty() || imagemEscalaCinza.empty())
    {
        cout << "Could not read the image: " << image_path << endl;
        return 1;
    }

    double lambdaColorido = 10;
    double lambdaEscalaCinza = 5;

    // Exibe as imagens
    imshow("Imagem Original Colorida", imagemColorida);

    // Inicia a contagem do tempo para construir o grafo, executar Kruskal e segmentar
    clock_t inicioColorida = clock();
    Grafo grafoImagemColorida = construirGrafoColorida(imagemColorida);

    // Executa Kruskal para obter a AGM do grafo da imagem colorida
    Grafo agmImagemColorida = kruskal(grafoImagemColorida);
    
    // Segmenta a imagem usando a AGM do grafo
    vector<int> rotulosImagemColorida = segmentarComQuaziFlatZones(agmImagemColorida, lambdaColorido);
    // Calcula o tempo gasto em milissegundos
    double tempoColorida = (double)(clock() - inicioColorida) * 1000 / CLOCKS_PER_SEC;

    cout << "--- GRAFO COLORIDO ---" << endl;
    cout << "Quantidade de arestas do grafo original: " << grafoImagemColorida.arestas.size() << endl;
    cout << "Quantidade de vertices do grafo original: " << grafoImagemColorida.numeroVertices << endl;
    cout << "Quantidade de arestas da AGM: " << agmImagemColorida.arestas.size() << endl;
    cout << "Quantidade de vertices da AGM: " << agmImagemColorida.numeroVertices << endl;

    // Conta as regiões encontradas na imagem colorida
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

    // Inicia a contagem do tempo para construir o grafo, executar Kruskal e segmentar
    clock_t inicioEscalaCinza = clock();
    Grafo grafoEscalaCinza = construirGrafoEscalaCinza(imagemEscalaCinza);

    // Executa Kruskal para obter a AGM do grafo da imagem em cinza
    Grafo agmImagemEscalaCinza = kruskal(grafoEscalaCinza);

    cout << "Quantidade de arestas do grafo original: " << grafoEscalaCinza.arestas.size() << endl;
    cout << "Quantidade de vertices do grafo original: " << grafoEscalaCinza.numeroVertices << endl;
    cout << "Quantidade de arestas da AGM: " << agmImagemEscalaCinza.arestas.size() << endl;
    cout << "Quantidade de vertices da AGM: " << agmImagemEscalaCinza.numeroVertices << endl;
    
    // Segmenta a imagem usando a AGM do grafo
    vector<int> rotulosImagemEscalaCinza = segmentarComQuaziFlatZones(agmImagemEscalaCinza, lambdaEscalaCinza);
    // Calcula o tempo gasto em milissegundos
    double tempoEscalaCinza = (double)(clock() - inicioEscalaCinza) * 1000 / CLOCKS_PER_SEC;
    // Conta as regiões encontradas na imagem em cinza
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
