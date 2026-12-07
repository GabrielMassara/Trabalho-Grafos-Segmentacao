# Letra A — Felzenszwalb e Huttenlocher

**Artigo:** P. F. Felzenszwalb e D. P. Huttenlocher, [Efficient Graph-Based Image Segmentation](https://www.cs.cornell.edu/~dph/papers/seg-ijcv.pdf), 2004.

## Solução

A solução A implementa a segmentação baseada em grafos proposta por Felzenszwalb e Huttenlocher (2004). A imagem é representada por um grafo não direcionado, no qual cada pixel corresponde a um vértice e as arestas ligam seus vizinhos, incluindo as diagonais. Os pesos representam a diferença de intensidade entre pixels em escala de cinza ou a distância euclidiana entre suas cores. Antes da construção do grafo, uma suavização gaussiana é aplicada por padrão.

Os testes em cores e em escala de cinza utilizam os mesmos arquivos de `images/original/`. No modo cinza, o OpenCV lê a imagem diretamente com `IMREAD_GRAYSCALE`, sem precisar de uma cópia convertida.

As arestas são ordenadas por peso e processadas em ordem crescente, de forma semelhante ao algoritmo de Kruskal. A união de duas componentes é feita por uma estrutura Union-Find quando o peso da aresta satisfaz o limiar adaptativo `Int(C) + k/|C|`, calculado para cada componente. O parâmetro `k` influencia o tamanho das regiões; o algoritmo utiliza o critério durante o processamento das arestas, sem construir previamente uma árvore geradora mínima global.

Foram realizadas segmentações de três imagens, em cores e em escala de cinza, para `k = 100, 300 e 500`. Nos resultados registrados, o aumento de `k` reduziu a quantidade de regiões em todas as imagens e modalidades avaliadas. As imagens segmentadas e as medições de tempo e número de componentes estão em [images/saida](images/saida/). Os créditos das imagens estão em [SOURCES.md](images/SOURCES.md). Há também testes do critério de união e da construção do grafo em `testeFelzenszwalb.cpp`.

## Executar

Após a compilação descrita no [README geral](../README.md), na raiz do projeto:

```bash
./build/letraA "Letra A/images/original/objetos.jpg" color 300 resultado.png
./build/letraA "Letra A/images/original/objetos.jpg" grayscale 300 resultado.png --no-smooth
./build/letraA "Letra A/images/original/objetos.jpg" color 300 resultado.png --cor-media
./"Letra A"/experimentos.sh
```

Os argumentos são imagem, modo (`color` ou `grayscale`), valor de `k`, saída opcional, `--no-smooth` opcional (desliga a suavização) e `--cor-media` opcional (pinta cada região com a cor média dos seus pixels na imagem original. Sem ela, as regiões recebem cores aleatórias). As flags podem vir em qualquer ordem. O script de experimentos sobrescreve as saídas e medições existentes.
