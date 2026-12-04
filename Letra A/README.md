# Letra A — Segmentação por Felzenszwalb e Huttenlocher

A imagem é representada por um grafo não direcionado: cada pixel é um vértice e cada aresta liga pixels vizinhos. Usamos a vizinhança 8, incluindo diagonais sem repetir arestas. Em cinza, o peso é a diferença absoluta de intensidade; em cor, é a distância euclidiana dos canais RGB. Esta escolha para cor é compatível com o algoritmo geral; o artigo também descreve a segmentação independente dos três canais e a interseção das partições.

## Algoritmo

Cada vértice começa em uma componente com tamanho 1 e diferença interna 0. As arestas são ordenadas por peso, como em Kruskal. Para cada aresta entre duas componentes distintas, calculamos `T(C) = Int(C) + k/|C|` e fazemos a união somente se `peso <= min(T(C1), T(C2))`. `Int(C)` é o maior peso da árvore da componente. Pela ordem crescente, a última aresta aceita na união define a nova diferença interna. Diferentemente de Kruskal, há um critério para interromper uniões; não construímos uma AGM global previamente.

O Union-Find compartilhado usa compressão de caminhos e união por tamanho. Para V vértices e E arestas, o tempo é `O(E log E + E α(V))` e o espaço é `O(V + E)`. Para vizinhança 8, `E = O(V)`.

## Compilar, testar e executar

Na raiz, com CMake, compilador C++20 (requisito da main) e OpenCV instalados:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/letraA "Letra A/images/original/objetos.jpg" color 300 resultado.png
./build/letraA "Letra A/images/original/objetos.jpg" grayscale 300 resultado.png --no-smooth
./"Letra A"/experimentos.sh
```

Argumentos: caminho da imagem, `color` ou `grayscale`, `k` não negativo, saída opcional e `--no-smooth` opcional. A suavização gaussiana com sigma 0,8 é aplicada por padrão antes da construção do grafo. Não há pós-processamento por tamanho mínimo. A imagem de saída usa cores determinísticas distintas por região, limitada a imagens de até 2²⁴ pixels.

## Validação e resultados

O teste usa um grafo de cinco vértices com pesos conhecidos: com `k = 4`, une 0–1 e 2–3, rejeita 1–2 e mantém 4 isolado. Também testa união no limite, tamanho e diferença interna, vizinhança 4/8, duplicação e distância de cor. CTest executa ainda os testes existentes da letra C.

Foram processadas três fotografias em duas modalidades e com `k = 100, 300, 500`. As 18 saídas estão em `images/saida/color` e `images/saida/grayscale`; as contagens e tempos medidos estão em [resultados.csv](images/saida/resultados.csv). O tempo inclui leitura, suavização, construção do grafo e segmentação; não inclui renderização nem escrita. Reexecutar o script sobrescreve saídas e medições. As imagens originais e versões em cinza estão em `images/`; créditos e licenças em [SOURCES.md](images/SOURCES.md).

Referência: P. F. Felzenszwalb e D. P. Huttenlocher, [Efficient Graph-Based Image Segmentation](https://www.cs.cornell.edu/~dph/papers/seg-ijcv.pdf), 2004.
