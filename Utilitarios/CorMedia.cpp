#include <vector>

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

#include "CorMedia.h"

using namespace std;
using namespace cv;

Mat visualizarCorMedia(Mat imagem, vector<int> rotulos) {

    // se a imagem for em escala de cinza converte para 3 canais. nesse caso os 3 ficam com o mesmo valor
    if (imagem.channels() == 1) {
        cvtColor(imagem, imagem, COLOR_GRAY2BGR);
    }

    // soma das cores de cada regiao: uma posicao por rotulo, comecando em zero
    vector<Vec3d> soma(rotulos.size(), Vec3d(0, 0, 0));

    // quantidade de pixels de cada regiao, comecando em zero
    vector<int> quantidade(rotulos.size(), 0);

    // percorre todos os pixels somando a cor de cada um na regiao dele
    for (int linha = 0; linha < imagem.rows; linha++) {
        for (int coluna = 0; coluna < imagem.cols; coluna++) {
            int rotulo = rotulos[linha * imagem.cols + coluna];
            soma[rotulo] += Vec3d(imagem.at<Vec3b>(linha, coluna));
            quantidade[rotulo]++;
        }
    }

    // pinta cada pixel com a media da regiao dele
    Mat imagemSegmentada(imagem.rows, imagem.cols, CV_8UC3);
    for (int linha = 0; linha < imagem.rows; linha++) {
        for (int coluna = 0; coluna < imagem.cols; coluna++) {
            int rotulo = rotulos[linha * imagem.cols + coluna];
            // trunca a media das cores
            Vec3d media = soma[rotulo] / quantidade[rotulo];
            imagemSegmentada.at<Vec3b>(linha, coluna) = Vec3b((uchar)media[0], (uchar)media[1], (uchar)media[2]);
        }
    }

    return imagemSegmentada;
}
