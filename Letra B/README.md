# Letra B — Cousty e colaboradores

**Artigo:** Jean Cousty, Laurent Najman, Yukiko Kenmochi e Silvio Jamil Ferzoli Guimarães, *Hierarchical Segmentations with Graphs: Quasi-flat Zones, Minimum Spanning Trees, and Saliency Maps*, 2018. [DOI: 10.1007/s10851-017-0768-7](https://doi.org/10.1007/s10851-017-0768-7).

## Solução

A solução B constrói uma Árvore Geradora Mínima (AGM) sobre o grafo da imagem, utilizando os conceitos de quasi-flat zones apresentados por Cousty et al. (2018). Cada pixel é um vértice, e as arestas conectam vizinhos horizontais e verticais. Seus pesos são calculados pela diferença de intensidade, em escala de cinza, ou pela distância euclidiana entre as cores dos pixels.

A AGM é construída pelo algoritmo de Kruskal. Em seguida, as arestas da árvore com peso estritamente menor que o limiar `lambda` são usadas para unir os vértices por meio de Union-Find. As componentes resultantes formam as regiões da imagem. Valores maiores do limiar permitem mais uniões e tendem a produzir menos regiões.

A implementação processa a imagem `images/gatoMeme.jpeg` em duas modalidades, utilizando `lambda = 10` para a imagem colorida e `lambda = 5` para a imagem em escala de cinza. Os resultados estão em [images/saida](images/saida/), e o programa informa as quantidades de vértices, arestas e regiões. A solução produz uma partição para cada limiar definido no código; a hierarquia completa e os mapas de saliência discutidos no artigo não foram implementados.

## Executar

Após a compilação descrita no [README geral](../README.md):

```bash
cd "Letra B"
./letraB [imagem] [lambdaColorido] [lambdaEscalaCinza] [media|aleatoria]
```

Todos os argumentos são opcionais. os padrões são `images/gatoMeme.jpeg`, `10`, `5` e `media` (cada região pintada com a cor média dos seus pixels e `aleatoria` usa cores aleatórias). Exemplo: `./letraB images/gato.jpg 15 8 aleatoria`.

O programa abre janelas com os resultados e aguarda uma tecla entre as etapas. As imagens de saída são sobrescritas a cada execução.
