// Letra C - Segmentação de imagens por caminho mínimo (Dijkstra / Image Foresting Transform)
//
// Uso (rodar de dentro da pasta "Letra C"):
//   letraC [imagem] [opções]
//     --modo         cinza | colorido | ambos        (padrão: ambos)
//     --passo        N   lado do quadrado da grade   (padrão: 20)
//     --custo        soma | maximo                   (padrão: maximo)
//     --saida        pasta de saída                  (padrão: images/saida)
//     --sem-janelas  não abre janelas (útil para rodar vários experimentos)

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

using namespace std;
using namespace cv;
namespace fs = std::filesystem;

// Parâmetros que podem ser alterados pela linha de comando
struct Opcoes {
    string imagem = "images/gatoMeme.jpeg";
    string modo = "ambos";
    int passo = 20;
    string custo = "maximo";
    string saida = "images/saida";
    bool mostrar = true;
};

// ---------------------------------------------------------------------------
// Segmentação
// ---------------------------------------------------------------------------

// Recebe o grafo e as sementes e devolve o rótulo (índice da semente) de cada vértice.
// Parecida com a segmentarComQuaziFlatZones da Letra B, mas aqui usamos caminho mínimo em vez de Union-Find
vector<int> segmentarComIFT(Grafo grafo, vector<int> sementes, FuncaoCusto funcao) {

    // O Dijkstra precisa da lista de adjacência do grafo
    GrafoAdj grafoAdj = construirListaAdjacencia(grafo);

    // Cada semente conquista os vértices que consegue alcançar com menor custo
    ResultadoIFT resultado = executarIFT(grafoAdj, sementes, funcao);

    return resultado.rotulo;
}

// ---------------------------------------------------------------------------
// Sementes
// ---------------------------------------------------------------------------

// Grade regular
// Uma semente no centro de cada quadrado de lado "passo". Não olha para o conteúdo da imagem:
// é simples e previsível, mas pode colocar duas sementes dentro do mesmo objeto (excesso de
// regiões) ou nenhuma num objeto pequeno (ele é engolido pela vizinhança).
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

    // Garante uma semente no centro se a grade não gerou nenhuma
    if (sementes.empty()) {
        sementes.push_back(calcularIdVertice(linhas / 2, colunas, colunas / 2));
    }

    return sementes;
}

// ---------------------------------------------------------------------------
// Visualização
// ---------------------------------------------------------------------------

// Desenha as sementes (pontos vermelhos) sobre a imagem original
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

// Guarda uma linha por execução em resultados.csv (para montar as tabelas do relatório)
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

// Executa o pipeline completo para a imagem em um modo (colorida ou escala de cinza)
int processar(Opcoes opcoes, bool colorida) {
    // Nomes usados nos arquivos de saída (mesmos da Letra B: segmentada_colorida e segmentada_escala_cinza)
    const string modo = colorida ? "colorida" : "escala_cinza";

    string caminhoImagem = samples::findFile(opcoes.imagem);
    Mat imagem = carregarImagem(caminhoImagem, colorida);

    // Verifica se conseguimos abrir a imagem
    if (imagem.empty()) {
        cout << "Could not read the image: " << caminhoImagem << endl;
        return 1;
    }

    using relogio = chrono::steady_clock;
    auto milissegundos = [](relogio::time_point inicio, relogio::time_point fim) {
        return chrono::duration<double, milli>(fim - inicio).count();
    };

    // 1) Imagem -> grafo (funções compartilhadas, seguindo a base da letra B)
    auto t0 = relogio::now();
    Grafo grafo = colorida ? construirGrafoColorida(imagem) : construirGrafoEscalaCinza(imagem);
    auto t1 = relogio::now();

    // 2) escolha das sementes (grade regular)
    vector<int> sementes = sementesGrade(imagem.rows, imagem.cols, opcoes.passo);

    // 3) segmentação (lista de adjacência + Dijkstra com várias origens)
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

    // 4) imagens de saída
    fs::create_directories(opcoes.saida);
    string nomeImagem = fs::path(opcoes.imagem).stem().string();
    string prefixo = opcoes.saida + "/segmentada_" + modo + "_" + opcoes.custo;

    Mat imagemSegmentada = visualizarRotulos(rotulos, imagem.cols, imagem.rows);
    Mat imagemSementes = desenharSementes(imagem, sementes);

    imwrite(prefixo + ".png", imagemSegmentada);
    imwrite(prefixo + "_sementes.png", imagemSementes);

    registrarCSV(opcoes, nomeImagem, modo, grafo.numeroVertices, qtdArcos,
                 (int)sementes.size(), qtdRegioes, msGrafo, msIFT);

    // Exibir as imagens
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

    // O primeiro argumento (se não começar com --) é o caminho da imagem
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

        // Os demais argumentos precisam de um valor logo depois
        if (i + 1 >= argc) {
            cout << "Falta o valor de " << argumento << endl;
            return 1;
        }
        string valor = argv[++i];

        if (argumento == "--modo") opcoes.modo = valor;
        else if (argumento == "--passo") opcoes.passo = stoi(valor);
        else if (argumento == "--custo") opcoes.custo = valor;
        else if (argumento == "--saida") opcoes.saida = valor;
        else {
            cout << "Opcao desconhecida: " << argumento << endl;
            return 1;
        }
    }

    // A função de custo precisa ser uma das duas implementadas (evita escolher "soma" sem querer por causa de um erro de digitação)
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
