// Letra C - Segmentacao de imagens por CAMINHO MINIMO (Dijkstra / Image Foresting Transform)
//
// Uso (rodar de dentro da pasta "Letra C"):
//   letraC [imagem] [opcoes]
//     --modo         cinza | colorido | ambos        (padrao: ambos)
//     --sementes     grade | hminima | manual        (padrao: grade)
//     --passo        N   lado do quadrado da grade   (padrao: 20)
//     --h            X   profundidade minima do vale (padrao: 10)
//     --custo        soma | maximo                   (padrao: maximo)
//     --saida        pasta de saida                  (padrao: images/saida)
//     --sem-janelas  nao abre janelas (util para rodar varios experimentos)

#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <filesystem>
#include <random>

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

// parametros que podem ser alterados pela linha de comando
struct Opcoes {
    string imagem = "images/gatoMeme.jpeg";
    string modo = "ambos";
    string sementes = "grade";
    int passo = 20;
    float h = 10.0f;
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

// 1) GRADE REGULAR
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

// 2) MINIMOS REGIONAIS DO GRADIENTE (h-minima)
// O gradiente mede o quanto a cor muda ao redor de cada pixel: e baixo dentro de regioes
// homogeneas e alto nas bordas. Os "vales" (minimos) do gradiente ficam no interior dos objetos,
// entao uma semente por vale tende a dar uma semente por objeto.
// Problema: ruido cria vales minusculos e falsos. O parametro h elimina todo vale cuja
// "profundidade" seja menor que h. h maior -> menos sementes -> menos regioes.

// magnitude do gradiente (Sobel) somando os canais; normalizada para que um degrau de 255 valha ~255
Mat calcularGradiente(Mat imagem) {
    Mat flutuante;
    imagem.convertTo(flutuante, CV_32F);

    vector<Mat> canais;
    split(flutuante, canais);

    Mat soma = Mat::zeros(imagem.size(), CV_32F);
    for (const Mat& canal : canais) {
        Mat gx, gy;
        Sobel(canal, gx, CV_32F, 1, 0, 3);
        Sobel(canal, gy, CV_32F, 0, 1, 3);
        soma += gx.mul(gx) + gy.mul(gy);
    }

    sqrt(soma, soma);
    soma /= 4.0f;

    return soma;
}

// reconstrucao morfologica por erosao do marcador (g + h) sobre g.
// Equivale a "encher" todos os vales de profundidade menor que h.
Mat reconstrucaoPorErosao(Mat g, float h) {
    Mat marcador = g + h;
    Mat elemento = getStructuringElement(MORPH_CROSS, Size(3, 3));
    Mat anterior, erodido;

    // repete ate nao mudar mais nada
    do {
        anterior = marcador.clone();
        erode(marcador, erodido, elemento);
        max(erodido, g, marcador);
    } while (countNonZero(marcador != anterior) > 0);

    return marcador;
}

vector<int> sementesHMinima(Mat imagem, float h) {
    const int linhas = imagem.rows;
    const int colunas = imagem.cols;

    Mat g = calcularGradiente(imagem);
    Mat rec = reconstrucaoPorErosao(g, h);

    // minimo regional = plato (componente conexa de pixels com o mesmo valor) sem nenhum vizinho menor
    vector<bool> visitado(linhas * colunas, false);
    vector<int> sementes;
    const int dl[4] = {0, 0, 1, -1};
    const int dc[4] = {1, -1, 0, 0};

    for (int l0 = 0; l0 < linhas; l0++) {
        for (int c0 = 0; c0 < colunas; c0++) {
            int id0 = calcularIdVertice(l0, colunas, c0);
            if (visitado[id0]) {
                continue;
            }

            const float valor = rec.at<float>(l0, c0);
            bool minimo = true;
            int melhor = id0;
            float menorGradiente = g.at<float>(l0, c0);

            // percorre todo o plato desse pixel
            vector<int> pilha = {id0};
            visitado[id0] = true;

            while (!pilha.empty()) {
                int id = pilha.back();
                pilha.pop_back();
                int l = id / colunas;
                int c = id % colunas;

                // dentro do plato, escolhe como semente o pixel de menor gradiente original
                if (g.at<float>(l, c) < menorGradiente) {
                    menorGradiente = g.at<float>(l, c);
                    melhor = id;
                }

                for (int k = 0; k < 4; k++) {
                    int nl = l + dl[k];
                    int nc = c + dc[k];
                    if (nl < 0 || nl >= linhas || nc < 0 || nc >= colunas) {
                        continue;
                    }

                    float vizinho = rec.at<float>(nl, nc);
                    if (vizinho < valor) {
                        // tem um vizinho mais baixo, entao nao e minimo
                        minimo = false;
                    } else if (vizinho == valor) {
                        int idVizinho = calcularIdVertice(nl, colunas, nc);
                        if (!visitado[idVizinho]) {
                            visitado[idVizinho] = true;
                            pilha.push_back(idVizinho);
                        }
                    }
                }
            }

            if (minimo) {
                sementes.push_back(melhor);
            }
        }
    }

    return sementes;
}

// 3) SEMENTES MANUAIS (marcadores desenhados pelo usuario)
// Clique esquerdo adiciona uma semente. Enter/Espaco termina, 'z' desfaz, ESC cancela.
// E a forma "classica" de segmentacao interativa: o usuario diz o que e cada objeto.
struct EstadoManual {
    Mat base;
    Mat exibicao;
    vector<Point> pontos;
};

const string JANELA_MANUAL = "Marque as sementes (clique) - Enter termina, z desfaz, ESC cancela";

void redesenharManual(EstadoManual& estado) {
    estado.base.copyTo(estado.exibicao);
    for (const Point& ponto : estado.pontos) {
        circle(estado.exibicao, ponto, 3, Scalar(0, 0, 255), FILLED);
    }
    imshow(JANELA_MANUAL, estado.exibicao);
}

void callbackMouse(int evento, int x, int y, int, void* dados) {
    EstadoManual* estado = (EstadoManual*)dados;
    if (evento == EVENT_LBUTTONDOWN) {
        estado->pontos.push_back(Point(x, y));
        redesenharManual(*estado);
    }
}

vector<int> sementesManuais(Mat imagem) {
    EstadoManual estado;
    if (imagem.channels() == 1) {
        cvtColor(imagem, estado.base, COLOR_GRAY2BGR);
    } else {
        estado.base = imagem.clone();
    }

    namedWindow(JANELA_MANUAL, WINDOW_AUTOSIZE);
    setMouseCallback(JANELA_MANUAL, callbackMouse, &estado);
    redesenharManual(estado);

    while (true) {
        int tecla = waitKey(20);
        if (tecla == 13 || tecla == 32) {
            // Enter ou Espaco
            break;
        }
        if (tecla == 27) {
            // ESC
            estado.pontos.clear();
            break;
        }
        if ((tecla == 'z' || tecla == 'Z') && !estado.pontos.empty()) {
            estado.pontos.pop_back();
            redesenharManual(estado);
        }
    }
    destroyWindow(JANELA_MANUAL);

    vector<int> sementes;
    for (const Point& ponto : estado.pontos) {
        sementes.push_back(calcularIdVertice(ponto.y, imagem.cols, ponto.x));
    }

    return sementes;
}

// ---------------------------------------------------------------------------
// VISUALIZACAO
// ---------------------------------------------------------------------------

// pinta cada regiao com a cor media dos pixels originais dela (mais facil de comparar com o original)
Mat visualizarMedias(Mat imagem, vector<int> rotulos, int qtdRotulos) {
    Mat base;
    if (imagem.channels() == 1) {
        cvtColor(imagem, base, COLOR_GRAY2BGR);
    } else {
        base = imagem;
    }

    vector<Vec3d> soma(qtdRotulos, Vec3d(0, 0, 0));
    vector<long long> contagem(qtdRotulos, 0);

    // soma as cores de cada regiao
    for (int linha = 0; linha < base.rows; linha++) {
        for (int coluna = 0; coluna < base.cols; coluna++) {
            int rotulo = rotulos[calcularIdVertice(linha, base.cols, coluna)];
            Vec3b pixel = base.at<Vec3b>(linha, coluna);
            soma[rotulo] += Vec3d(pixel[0], pixel[1], pixel[2]);
            contagem[rotulo]++;
        }
    }

    // pinta cada pixel com a media da regiao dele
    Mat saida(base.size(), CV_8UC3);
    for (int linha = 0; linha < base.rows; linha++) {
        for (int coluna = 0; coluna < base.cols; coluna++) {
            int rotulo = rotulos[calcularIdVertice(linha, base.cols, coluna)];
            Vec3d media = soma[rotulo] / (double)contagem[rotulo];
            saida.at<Vec3b>(linha, coluna) = Vec3b(
                saturate_cast<uchar>(media[0]),
                saturate_cast<uchar>(media[1]),
                saturate_cast<uchar>(media[2])
            );
        }
    }

    return saida;
}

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
void registrarCSV(Opcoes opcoes, string nomeImagem, string modo, double parametro, int vertices, long long arcos,
                  int qtdSementes, int qtdRegioes, double msGrafo, double msIFT) {
    const string caminho = opcoes.saida + "/resultados.csv";
    bool novo = !fs::exists(caminho);

    ofstream arquivo(caminho, ios::app);
    if (novo) {
        arquivo << "imagem,modo,sementes,custo,parametro,vertices,arcos,qtdSementes,regioes,msGrafo,msIFT\n";
    }

    arquivo << nomeImagem << "," << modo << "," << opcoes.sementes << "," << opcoes.custo << "," << parametro << ","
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

    // 2) escolha das sementes
    vector<int> sementes;
    double parametro = 0;
    if (opcoes.sementes == "grade") {
        sementes = sementesGrade(imagem.rows, imagem.cols, opcoes.passo);
        parametro = opcoes.passo;
    } else if (opcoes.sementes == "hminima") {
        sementes = sementesHMinima(imagem, opcoes.h);
        parametro = opcoes.h;
    } else if (opcoes.sementes == "manual") {
        sementes = sementesManuais(imagem);
    } else {
        cout << "Tipo de semente invalido: " << opcoes.sementes << endl;
        return 1;
    }

    if (sementes.empty()) {
        cout << "Nenhuma semente selecionada; usando grade com passo " << opcoes.passo << endl;
        sementes = sementesGrade(imagem.rows, imagem.cols, opcoes.passo);
    }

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
    cout << "Quantidade de sementes (" << opcoes.sementes << "): " << sementes.size() << endl;
    cout << "Quantidade de regioes: " << qtdRegioes << endl;
    cout << "Tempo para montar o grafo: " << msGrafo << " ms | Tempo da segmentacao: " << msIFT << " ms" << endl;

    // 4) imagens de saida
    fs::create_directories(opcoes.saida);
    string nomeImagem = fs::path(opcoes.imagem).stem().string();
    string prefixo = opcoes.saida + "/segmentada_" + modo + "_" + opcoes.sementes + "_" + opcoes.custo;

    Mat imagemSegmentada = visualizarRotulos(rotulos, imagem.cols, imagem.rows);
    Mat imagemMedias = visualizarMedias(imagem, rotulos, (int)sementes.size());
    Mat imagemSementes = desenharSementes(imagem, sementes);

    imwrite(prefixo + ".png", imagemSegmentada);
    imwrite(prefixo + "_media.png", imagemMedias);
    imwrite(prefixo + "_sementes.png", imagemSementes);

    registrarCSV(opcoes, nomeImagem, modo, parametro, grafo.numeroVertices, qtdArcos,
                 (int)sementes.size(), qtdRegioes, msGrafo, msIFT);

    // exibir as imagens
    if (opcoes.mostrar || opcoes.sementes == "manual") {
        imshow("Imagem Original " + modo, imagem);
        imshow("Sementes " + modo, imagemSementes);
        imshow("Imagem Segmentada " + modo, imagemSegmentada);
        imshow("Cor media das regioes " + modo, imagemMedias);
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
        else if (argumento == "--sementes") opcoes.sementes = valor;
        else if (argumento == "--passo") opcoes.passo = stoi(valor);
        else if (argumento == "--h") opcoes.h = stof(valor);
        else if (argumento == "--custo") opcoes.custo = valor;
        else if (argumento == "--saida") opcoes.saida = valor;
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
