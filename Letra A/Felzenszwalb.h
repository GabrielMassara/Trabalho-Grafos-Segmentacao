#ifndef FELZENSZWALB_H
#define FELZENSZWALB_H

#include "Grafo.h"
#include <vector>

// Retorna a raiz do grupo de cada vértice
vector<int> segmentarFelzenszwalb(Grafo grafo, double k);

#endif
