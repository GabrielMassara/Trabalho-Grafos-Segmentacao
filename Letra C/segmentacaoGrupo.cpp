// Letra C - Segmentação de imagens por caminho mínimo (Dijkstra / IFT)
//
// Uso (executar dentro da pasta "Letra C"):
//   letraC [imagem] [opções]
//     --modo         cinza | colorido | ambos        (padrão: ambos)
//     --passo        N   lado do quadrado da grade   (padrão: 20)
//     --custo        soma | maximo                   (padrão: maximo)
//     --saida        pasta de saída                  (padrão: images/saida)
//     --sem-janelas  não abre janelas (útil para executar vários experimentos)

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

// Guarda as opções que podem ser alteradas pela linha de comando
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

// Recebe o grafo e as sementes e retorna o rótulo de cada vértice.
// Usa caminhos de menor custo no lugar da união de grupos feita na letra B.
vector<int> segmentarComIFT(Grafo grafo, vector<int> sementes, FuncaoCusto funcao) {

    // Prepara as listas de vizinhos para executar o Dijkstra
    GrafoAdj grafoAdj = construirListaAdjacencia(grafo);

    // Encontra a semente que alcança cada vértice com menor custo
    ResultadoIFT resultado = executarIFT(grafoAdj, sementes, funcao);

    return resultado.rotulo;
}

// ---------------------------------------------------------------------------
// Sementes
// ---------------------------------------------------------------------------

// Grade regular
// Coloca uma semente no centro de cada quadrado de lado "passo".
// Como não considera o conteúdo da imagem, pode colocar várias sementes no mesmo objeto
// ou deixar um objeto pequeno sem semente, juntando-o a uma região vizinha.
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

// Desenha as sementes como pontos vermelhos sobre a imagem original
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

// Guarda uma linha por execução em resultados.csv para as tabelas do relatório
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

// Executa todas as etapas para a imagem colorida ou em cinza
int processar(Opcoes opcoes, bool colorida) {
    // Define o nome do modo para os arquivos de saída, seguindo a letra B
    const string modo = colorida ? "colorida" : "escala_cinza";

    string caminhoImagem = samples::findFile(opcoes.imagem);
    Mat imagem = carregarImagem(caminhoImagem, colorida);

    // Verifica se a imagem foi carregada
    if (imagem.empty()) {
        cout << "Could not read the image: " << caminhoImagem << endl;
        return 1;
    }

    using relogio = chrono::steady_clock;
    auto milissegundos = [](relogio::time_point inicio, relogio::time_point fim) {
        return chrono::duration<double, milli>(fim - inicio).count();
    };

    // Constrói o grafo da imagem, seguindo a mesma base da letra B
    auto t0 = relogio::now();
    Grafo grafo = colorida ? construirGrafoColorida(imagem) : construirGrafoEscalaCinza(imagem);
    auto t1 = relogio::now();

    // Escolhe as sementes em uma grade regular
    vector<int> sementes = sementesGrade(imagem.rows, imagem.cols, opcoes.passo);

    // Segmenta a imagem com Dijkstra a partir das sementes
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

    // Salva as imagens de saída
    fs::create_directories(opcoes.saida);
    string nomeImagem = fs::path(opcoes.imagem).stem().string();
    string prefixo = opcoes.saida + "/segmentada_" + modo + "_" + opcoes.custo;

    Mat imagemSegmentada = visualizarRotulos(rotulos, imagem.cols, imagem.rows);
    Mat imagemSementes = desenharSementes(imagem, sementes);

    imwrite(prefixo + ".png", imagemSegmentada);
    imwrite(prefixo + "_sementes.png", imagemSementes);

    registrarCSV(opcoes, nomeImagem, modo, grafo.numeroVertices, qtdArcos,
                 (int)sementes.size(), qtdRegioes, msGrafo, msIFT);

    // Exibe as imagens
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

    // Lê o caminho da imagem no primeiro argumento, se ele não começar com --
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

        // Verifica se existe um valor após a opção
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

    // Verifica se a função de custo informada é soma ou maximo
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
