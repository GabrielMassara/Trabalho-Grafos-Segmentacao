// Letra C - Segmentacao de imagens por CAMINHO MINIMO (Dijkstra / Image Foresting Transform)
//
// Uso (rodar de dentro da pasta "Letra C"):
//   letraC [imagem] [opcoes]
//     --modo         cinza | colorido | ambos        (padrao: ambos)
//     --passo        N   lado do quadrado da grade   (padrao: 20)
//     --custo        soma | maximo                   (padrao: maximo)
//     --cor          media | aleatoria               (padrao: aleatoria)
//     --saida        pasta de saida                  (padrao: images/saida)
//     --sem-janelas  nao abre janelas (util para rodar varios experimentos)

#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <filesystem>

#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>

#include "Grafo.h"
#include "Imagem.h"
#include "Dijkstra.h"
#include "CorMedia.h"

using namespace std;
using namespace cv;
namespace fs = std::filesystem;

// true: pinta cada regiao com a cor media dos pixels dela
// false: pinta cada regiao com uma cor aleatoria
// alterado pela opcao --cor
bool usarCorMedia = false;

// parametros que podem ser alterados pela linha de comando
struct Opcoes {
    string imagem = "images/gatoMeme.jpeg";
    string modo = "ambos";
    int passo = 20;
    string custo = "maximo";
    string saida = "images/saida";
    bool mostrar = true;
};

// ---------------------------------------------------------------------------
// SEGMENTACAO
// ---------------------------------------------------------------------------

// recebe o grafo e as sementes e devolve o rotulo (indice da semente) de cada vertice.
// Parecida com a segmentarComQuaziFlatZones da Letra B, mas aqui usamos caminho minimo em vez de Union-Find
vector<int> segmentarComIFT(Grafo grafo, vector<int> sementes, FuncaoCusto funcao) {

    // o Dijkstra precisa da lista de adjacencia do grafo
    GrafoAdj grafoAdj = construirListaAdjacencia(grafo);

    // cada semente conquista os vertices que consegue alcancar com menor custo
    ResultadoIFT resultado = executarIFT(grafoAdj, sementes, funcao);

    return resultado.rotulo;
}

// ---------------------------------------------------------------------------
// SEMENTES
// ---------------------------------------------------------------------------

// GRADE REGULAR
// Uma semente no centro de cada quadrado de lado "passo". Nao olha para o conteudo da imagem:
// e simples e previsivel, mas pode colocar duas sementes dentro do mesmo objeto (excesso de
// regioes) ou nenhuma num objeto pequeno (ele e engolido pela vizinhanca).
vector<int> sementesGrade(int linhas, int colunas, int passo) {
    vector<int> sementes;

    if (passo < 1) {
        passo = 1;
    }

    for (int linha = passo / 2; linha < linhas; linha += passo) {
        for (int coluna = passo / 2; coluna < colunas; coluna += passo) {
            sementes.push_back(calcularIdVertice(linha, colunas, coluna));
        }
    }

    // imagem menor que o passo: garante pelo menos uma semente no centro
    if (sementes.empty()) {
        sementes.push_back(calcularIdVertice(linhas / 2, colunas, colunas / 2));
    }

    return sementes;
}

// ---------------------------------------------------------------------------
// VISUALIZACAO
// ---------------------------------------------------------------------------

// desenha as sementes (pontos vermelhos) sobre a imagem original
Mat desenharSementes(Mat imagem, vector<int> sementes) {
    Mat saida;
    if (imagem.channels() == 1) {
        cvtColor(imagem, saida, COLOR_GRAY2BGR);
    } else {
        saida = imagem.clone();
    }

    for (int semente : sementes) {
        circle(saida, Point(semente % imagem.cols, semente / imagem.cols), 2, Scalar(0, 0, 255), FILLED);
    }

    return saida;
}

// guarda uma linha por execucao em resultados.csv (para montar as tabelas do relatorio)
void registrarCSV(Opcoes opcoes, string nomeImagem, string modo, int vertices, long long arcos,
                  int qtdSementes, int qtdRegioes, double msGrafo, double msIFT) {
    const string caminho = opcoes.saida + "/resultados.csv";
    bool novo = !fs::exists(caminho);

    ofstream arquivo(caminho, ios::app);
    if (novo) {
        arquivo << "imagem,modo,custo,passo,vertices,arcos,qtdSementes,regioes,msGrafo,msIFT\n";
    }

    arquivo << nomeImagem << "," << modo << "," << opcoes.custo << "," << opcoes.passo << ","
            << vertices << "," << arcos << "," << qtdSementes << "," << qtdRegioes << ","
            << msGrafo << "," << msIFT << "\n";
}

// executa o pipeline completo para a imagem em um modo (colorida ou escala de cinza)
int processar(Opcoes opcoes, bool colorida) {
    // nomes usados nos arquivos de saida (mesmos da Letra B: segmentada_colorida e segmentada_escala_cinza)
    const string modo = colorida ? "colorida" : "escala_cinza";

    string caminhoImagem = samples::findFile(opcoes.imagem);
    Mat imagem = carregarImagem(caminhoImagem, colorida);

    // verifica se conseguimos abrir a imagem
    if (imagem.empty()) {
        cout << "Could not read the image: " << caminhoImagem << endl;
        return 1;
    }

    using relogio = chrono::steady_clock;
    auto milissegundos = [](relogio::time_point inicio, relogio::time_point fim) {
        return chrono::duration<double, milli>(fim - inicio).count();
    };

    // 1) imagem -> grafo (mesma funcao da Letra B)
    auto t0 = relogio::now();
    Grafo grafo = colorida ? construirGrafoColorida(imagem) : construirGrafoEscalaCinza(imagem);
    auto t1 = relogio::now();

    // 2) escolha das sementes (grade regular)
    vector<int> sementes = sementesGrade(imagem.rows, imagem.cols, opcoes.passo);

    // 3) segmentacao (lista de adjacencia + Dijkstra com varias origens)
    FuncaoCusto funcao = (opcoes.custo == "maximo") ? FuncaoCusto::MAXIMO : FuncaoCusto::SOMA;

    auto t2 = relogio::now();
    vector<int> rotulos = segmentarComIFT(grafo, sementes, funcao);
    auto t3 = relogio::now();

    double msGrafo = milissegundos(t0, t1);
    double msIFT = milissegundos(t2, t3);
    int qtdRegioes = contarDiferentes(rotulos);
    long long qtdArcos = 2LL * grafo.arestas.size();

    cout << "--- GRAFO " << (colorida ? "COLORIDO" : "EM ESCALA DE CINZA") << " ---" << endl;
    cout << "Quantidade de vertices do grafo: " << grafo.numeroVertices << endl;
    cout << "Quantidade de arestas do grafo: " << grafo.arestas.size() << endl;
    cout << "Quantidade de sementes (grade, passo " << opcoes.passo << "): " << sementes.size() << endl;
    cout << "Quantidade de regioes: " << qtdRegioes << endl;
    cout << "Tempo para montar o grafo: " << msGrafo << " ms | Tempo da segmentacao: " << msIFT << " ms" << endl;

    // 4) imagens de saida
    fs::create_directories(opcoes.saida);
    string nomeImagem = fs::path(opcoes.imagem).stem().string();
    string prefixo = opcoes.saida + "/segmentada_" + modo + "_" + opcoes.custo;

    Mat imagemSegmentada = visualizarRotulos(rotulos, imagem.cols, imagem.rows);
    if (usarCorMedia) {
        imagemSegmentada = visualizarCorMedia(imagem, rotulos);
    }
    Mat imagemSementes = desenharSementes(imagem, sementes);

    imwrite(prefixo + ".png", imagemSegmentada);
    imwrite(prefixo + "_sementes.png", imagemSementes);

    registrarCSV(opcoes, nomeImagem, modo, grafo.numeroVertices, qtdArcos,
                 (int)sementes.size(), qtdRegioes, msGrafo, msIFT);

    // exibir as imagens
    if (opcoes.mostrar) {
        imshow("Imagem Original " + modo, imagem);
        imshow("Sementes " + modo, imagemSementes);
        imshow("Imagem Segmentada " + modo, imagemSegmentada);
        waitKey(0);
        destroyAllWindows();
    }

    cout << "+--------------------+" << endl;

    return 0;
}

int main(int argc, char** argv) {
    Opcoes opcoes;

    // o primeiro argumento (se nao comecar com --) e o caminho da imagem
    int i = 1;
    if (argc > 1 && string(argv[1]).rfind("--", 0) != 0) {
        opcoes.imagem = argv[1];
        i = 2;
    }

    for (; i < argc; i++) {
        string argumento = argv[i];

        if (argumento == "--sem-janelas") {
            opcoes.mostrar = false;
            continue;
        }

        // os demais argumentos precisam de um valor logo depois
        if (i + 1 >= argc) {
            cout << "Falta o valor de " << argumento << endl;
            return 1;
        }
        string valor = argv[++i];

        if (argumento == "--modo") opcoes.modo = valor;
        else if (argumento == "--passo") opcoes.passo = stoi(valor);
        else if (argumento == "--custo") opcoes.custo = valor;
        else if (argumento == "--saida") opcoes.saida = valor;
        else if (argumento == "--cor") {
            if (valor == "media") usarCorMedia = true;
            else if (valor == "aleatoria") usarCorMedia = false;
            else {
                cout << "Cor invalida: " << valor << " (use media ou aleatoria)" << endl;
                return 1;
            }
        }
        else {
            cout << "Opcao desconhecida: " << argumento << endl;
            return 1;
        }
    }

    // a funcao de custo precisa ser uma das duas implementadas (evita escolher "soma" sem querer por causa de um erro de digitacao)
    if (opcoes.custo != "soma" && opcoes.custo != "maximo") {
        cout << "Funcao de custo invalida: " << opcoes.custo << " (use soma ou maximo)" << endl;
        return 1;
    }

    int erro = 0;
    if (opcoes.modo == "colorido" || opcoes.modo == "ambos") {
        erro |= processar(opcoes, true);
    }
    if (opcoes.modo == "cinza" || opcoes.modo == "ambos") {
        erro |= processar(opcoes, false);
    }

    return erro;
}
