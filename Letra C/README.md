# Letra C — Image Foresting Transform

**Artigo:** Alexandre X. Falcão, Jorge Stolfi e Roberto de Alencar Lotufo, [The Image Foresting Transform: Theory, Algorithms, and Applications](https://doi.org/10.1109/TPAMI.2004.1261076), 2004.

## Solução

A solução C implementa uma segmentação baseada na Image Foresting Transform (IFT), apresentada por Falcão, Stolfi e Lotufo (2004). A imagem é representada por um grafo não direcionado e ponderado em que os pixels são vértices, com arestas entre vizinhos horizontais e verticais (4-conectividade). O peso de cada aresta é a diferença absoluta de intensidade, nas imagens em cinza, ou a distância euclidiana entre as cores, nas imagens coloridas.

A segmentação utiliza uma implementação de Dijkstra com múltiplas origens sobre uma lista de adjacência: a partir das sementes, o algoritmo encontra caminhos de menor custo e atribui cada pixel à semente que o alcança com menor custo. A fila de prioridade é um Min-Heap com desempate FIFO, e as entradas desatualizadas da fila são descartadas. O resultado é uma floresta de caminhos ótimos, com os mapas de custo, predecessor, raiz e rótulo.

São oferecidas duas funções de custo de caminho: `soma` (`fsum`), a soma dos pesos das arestas do caminho, e `maximo` (`fmax`), o maior peso encontrado no caminho, que é o padrão. As sementes são distribuídas em uma grade regular, com espaçamento configurável pela opção `--passo`.

Para cada execução, são geradas a imagem dos rótulos e a imagem com as sementes, além de uma linha com as medições de tempo em `images/saida/resultados.csv`. O arquivo `testeIFT.cpp` verifica a IFT em grafos pequenos com resultado conhecido e a compara com Bellman-Ford em grafos gerados a partir de imagens aleatórias.

## Executar

Após a compilação descrita no [README geral](../README.md):

```bash
cd "Letra C"
./letraC --sem-janelas
./letraC --custo soma --passo 30 --sem-janelas
./testeIFT
```

Por padrão, o programa usa `images/gatoMeme.jpeg`, processa cor e cinza, usa sementes em grade de passo 20 e custo `maximo`. Um caminho de imagem pode ser informado como primeiro argumento. As opções são:

| Opção | Valores | Padrão |
|---|---|---|
| `--modo` | `cinza`, `colorido` ou `ambos` | `ambos` |
| `--passo` | lado, em pixels, do quadrado da grade de sementes | `20` |
| `--custo` | `soma` ou `maximo` | `maximo` |
| `--cor` | `media` (cor média de cada região) ou `aleatoria` | `aleatoria` |
| `--saida` | pasta de saída | `images/saida` |
| `--sem-janelas` | não abre janelas | abre as janelas |

As imagens são salvas como `segmentada_<modo>_<custo>.png` e `segmentada_<modo>_<custo>_sementes.png`. Cada execução acrescenta uma linha por modalidade ao CSV e pode sobrescrever imagens com o mesmo nome.

## Resultados

Os resultados em [images/saida](images/saida/) foram gerados com `gatoMeme.jpeg`, sementes em grade de passo 20 e as duas funções de custo, em cores e em escala de cinza.
