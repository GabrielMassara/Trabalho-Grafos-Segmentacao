#ifndef FELZENSZWALB_H
#define FELZENSZWALB_H

#include "Grafo.h"
#include <vector>

// Retorna o representante da componente de cada vértice.
vector<int> segmentarFelzenszwalb(Grafo grafo, double k);

#endif
