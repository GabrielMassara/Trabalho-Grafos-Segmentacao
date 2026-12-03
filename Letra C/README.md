# Letra C - Segmentação por caminho mínimo (Dijkstra / IFT)

Artigo: Falcão, Stolfi, Lotufo - *The Image Foresting Transform*, IEEE TPAMI 26(1), 2004.

## Ideia
Cada pixel é um vértice (vizinhança-4) e o peso do arco é a diferença de cor entre os pixels
(mesmo grafo da Letra B). A IFT é um **Dijkstra com várias origens (sementes)**: cada semente
"conquista" os pixels que alcança com menor custo e cada semente vira uma região.

## Onde está cada coisa
- `Utilitarios/Imagem.h/.cpp`   grafo da imagem, pesos, carregar imagem, visualizar rótulos (funções da Letra B, compartilhadas)
- `Utilitarios/Dijkstra.h/.cpp` lista de adjacência + Dijkstra multi-fonte (custo `soma` ou `maximo`)
- `segmentacaoGrupo.cpp`        sementes (`grade`, `hminima`, `manual`), segmentação, saídas e `main`
- `testeIFT.cpp`                testa o Dijkstra contra Bellman-Ford em imagens aleatórias

## Sementes
- **grade**: uma semente a cada `--passo` pixels, sem olhar a imagem.
- **hminima**: uma semente em cada "vale" do gradiente; `--h` descarta vales rasos (ruído). `h` maior = menos regiões.
- **manual**: você clica nos objetos (Enter termina, `z` desfaz, ESC cancela).

## Custo do caminho
- **maximo** (fmax, padrão): só olha o maior salto de cor do caminho; respeita melhor as bordas.
- **soma** (fsum): Dijkstra clássico; regiões compactas, mas pode "vazar" por bordas fracas.

Empates na fila são resolvidos por FIFO (com o mesmo custo, sai quem entrou primeiro). Um vértice só muda de
semente quando o novo custo é estritamente menor, então vale o primeiro caminho encontrado.

## Opções
`--modo cinza|colorido|ambos`, `--sementes grade|hminima|manual`, `--passo N`, `--h X`,
`--custo soma|maximo` (padrão: `maximo`), `--saida pasta`, `--sem-janelas`.
Um caminho de imagem pode ser passado como primeiro argumento (padrão: `images/gatoMeme.jpeg`).
Como compilar e executar: ver o `README.md` da raiz.
