#include "Felzenszwalb.h"
#include "Imagem.h"
#include "CorMedia.h"

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <chrono>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

// true: pinta cada regiao com a cor media dos pixels dela
// false: pinta cada regiao com uma cor aleatoria
// ligado pela flag --cor-media
bool usarCorMedia = false;

int main(int argc, char** argv) {
    try {
        if (argc < 4 || argc > 7) {
            throw invalid_argument("Uso: letraA imagem color|grayscale k [saida.png] [--no-smooth] [--cor-media]");
        }

        string modo = argv[2];
        if (modo != "color" && modo != "grayscale") {
            throw invalid_argument("Modalidade deve ser color ou grayscale");
        }

        size_t caracteresLidos = 0;
        double k = stod(argv[3], &caracteresLidos);
        if (caracteresLidos != string(argv[3]).size() || !isfinite(k) || k < 0) {
            throw invalid_argument("k deve ser um numero finito nao negativo");
        }

        bool suavizar = true;
        bool informouSaida = false;
        string saida = "segmentada.png";
        for (int i = 4; i < argc; i++) {
            if (string(argv[i]) == "--no-smooth") {
                suavizar = false;
            } else if (string(argv[i]) == "--cor-media") {
                usarCorMedia = true;
            } else if (!informouSaida) {
                saida = argv[i];
                informouSaida = true;
            } else {
                throw invalid_argument("Argumentos adicionais invalidos");
            }
        }

        auto inicio = chrono::steady_clock::now();
        bool colorida = modo == "color";
        Mat imagem = carregarImagem(argv[1], colorida);
        if (imagem.empty()) throw runtime_error("Nao foi possivel ler a imagem");
        if (imagem.total() > (1u << 24)) throw invalid_argument("Imagem excede 2^24 pixels");

        // Guarda a imagem sem suavização para calcular a cor média.
        Mat original = imagem.clone();

        // Suavizamos antes de calcular os pesos; a segmentação recebe só o grafo.
        if (suavizar) GaussianBlur(imagem, imagem, Size(), 0.8);
        Grafo grafo = colorida ? construirGrafoColorida(imagem, true)
                               : construirGrafoEscalaCinza(imagem, true);
        vector<int> rotulos = segmentarFelzenszwalb(std::move(grafo), k);
        auto fim = chrono::steady_clock::now();
        double tempo = chrono::duration<double, milli>(fim - inicio).count();

        Mat resultado = visualizarRotulosDeterministicos(rotulos, imagem.cols, imagem.rows);
        if (usarCorMedia) {
            resultado = visualizarCorMedia(original, rotulos);
        }
        if (!imwrite(saida, resultado)) throw runtime_error("Falha ao escrever imagem");

        cout << "Componentes: " << contarDiferentes(rotulos) << '\n';
        cout << "Tempo (leitura, suavizacao, grafo e segmentacao): " << tempo << " ms\n";
        cout << "Saida: " << saida << '\n';
        return 0;
    } catch (const exception& erro) {
        cerr << "Erro: " << erro.what() << '\n';
        return 1;
    }
}
