# Trabalho de Grafos — Segmentação de imagens

Implementações em C++ de três métodos de segmentação de imagens usando grafos. Cada pixel é um vértice, e as arestas ligam pixels vizinhos.

## Seções

- [Letra A — Felzenszwalb e Huttenlocher](Letra%20A/README.md): segmentação por componentes com limiar adaptativo.
- [Letra B — Cousty e colaboradores](Letra%20B/README.md): árvore geradora mínima e quasi-flat zones.
- [Letra C — Falcão, Stolfi e Lotufo](Letra%20C/README.md): Image Foresting Transform com caminhos mínimos e sementes.

Cada seção descreve o artigo, a implementação, a execução e os resultados disponíveis. As classes compartilhadas ficam em `Utilitarios/`.

## Compilação e testes

São necessários CMake, compilador com suporte a C++20 e OpenCV. Na raiz do projeto:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

Os comandos de execução estão nos READMEs de cada seção.
