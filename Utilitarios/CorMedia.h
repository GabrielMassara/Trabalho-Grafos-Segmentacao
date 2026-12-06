#ifndef COR_MEDIA_H
#define COR_MEDIA_H

#include <vector>

#include <opencv2/core.hpp>

using namespace std;
using namespace cv;

// pinta cada regiao (rotulo) com a cor media dos pixels dela na imagem original
Mat visualizarCorMedia(Mat imagem, vector<int> rotulos);

#endif
