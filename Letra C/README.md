# Letra C — Image Foresting Transform

**Artigo:** Alexandre X. Falcão, Jorge Stolfi e Roberto de Alencar Lotufo, [The Image Foresting Transform: Theory, Algorithms, and Applications](https://doi.org/10.1109/TPAMI.2004.1261076), 2004.

## Solução

A solução C implementa uma segmentação inspirada na Image Foresting Transform (IFT), apresentada por Falcão, Stolfi e Lotufo (2004). A imagem é representada por um grafo em que os pixels são vértices, com arestas entre vizinhos horizontais e verticais. Os pesos expressam diferenças de intensidade ou de cor entre pixels adjacentes.

A segmentação utiliza uma implementação de Dijkstra com múltiplas origens: a partir de sementes, o algoritmo encontra caminhos de menor custo e atribui cada pixel à semente correspondente. São oferecidas duas funções de custo: a soma dos pesos das arestas do caminho e o maior peso encontrado no caminho. As sementes podem ser distribuídas em uma grade, escolhidas a partir de mínimos do gradiente ou marcadas manualmente.

Os resultados disponíveis incluem a imagem `gatoMeme.jpeg` em cores e em escala de cinza, com sementes por grade ou mínimos do gradiente e com os dois custos de caminho. Para cada execução, são geradas imagens dos rótulos, das cores médias das regiões e das sementes, além de medições em CSV, disponíveis em [images/saida](images/saida/). O arquivo `testeIFT.cpp` compara os custos obtidos com Bellman-Ford em grafos gerados a partir de imagens aleatórias.

## Executar

Após a compilação descrita no [README geral](../README.md):

```bash
cd "Letra C"
./letraC --sem-janelas
./letraC --sementes hminima --h 10 --custo soma --sem-janelas
./letraC --sementes manual --modo colorido
```

Por padrão, o programa usa `images/gatoMeme.jpeg`, processa cor e cinza, seleciona sementes por grade e usa custo `maximo`. Um caminho de imagem pode ser informado como primeiro argumento. As opções incluem `--modo cinza|colorido|ambos`, `--sementes grade|hminima|manual`, `--passo N`, `--h X`, `--custo soma|maximo` e `--saida pasta`.

Na seleção manual, clique para adicionar sementes, use `z` para desfazer e Enter para terminar. Cada execução acrescenta uma linha por modalidade ao CSV e pode sobrescrever imagens com o mesmo nome.
