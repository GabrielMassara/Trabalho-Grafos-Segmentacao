 Trabalho de Grafos: Segmentação de Imagens

## Estrutura

```
Utilitarios/     código comum (Grafo, Kruskal, UnionFind, Imagem, Dijkstra)
Letra A/         Felzenszwalb, testes, experimentos e imagens
Letra B/         segmentacaoGrupo.cpp + images/
Letra C/         segmentacaoGrupo.cpp + testeIFT.cpp + images/
CMakeLists.txt   build de todas as letras
```

## Compilar

Na raiz do projeto:
```bash
cmake -S . -B build -G Ninja; cmake --build build; cd "Letra X"
```

## Executar

Rode de dentro da pasta da letra, porque as imagens são lidas por caminho relativo:
```bash
cd "Letra B"
../build/letraB.exe
```
O resultado é salvo em `Letra B/images/saida/`.

Letra C (caminho mínimo / IFT):
```bash
cd "Letra C"
./letraC.exe                                          # grade de sementes + custo maximo (padrao)
./letraC.exe --sementes hminima --h 10 --custo soma
./letraC.exe --sementes manual --modo colorido        # clique para marcar as sementes
./letraC.exe --sem-janelas --sementes hminima         # sem abrir janelas (experimentos)
./testeIFT.exe                                        # teste do Dijkstra contra Bellman-Ford
```
Cada execução salva as imagens em `Letra C/images/saida/` e acrescenta uma linha em `resultados.csv`.
Veja `Letra C/README.md` para o significado das opções.

## Letra A — Felzenszwalb

```bash
./build/letraA "Letra A/images/original/objetos.jpg" color 300 resultado.png
./build/letraA "Letra A/images/original/objetos.jpg" grayscale 300 resultado.png --no-smooth
ctest --test-dir build --output-on-failure
./"Letra A"/experimentos.sh
```

Veja [Letra A/README.md](Letra%20A/README.md) para o algoritmo, opções e resultados.

## Adicionar uma nova letra

1. Crie a pasta, por exemplo `Letra C/`, com o `.cpp` e a pasta `images/`.
2. Inclua os utilitários normalmente: `#include "Grafo.h"`, `#include "Kruskal.h"`.
   **Não copie** esses arquivos para a pasta da letra.
3. Adicione ao final do `CMakeLists.txt`:
   ```cmake
   add_executable(letraC "Letra C/main.cpp")
   target_link_libraries(letraC PRIVATE utilitarios ${OpenCV_LIBS})
   ```
4. Se criar um novo `.cpp` comum em `Utilitarios/`, adicione esse arquivo ao `add_library(utilitarios ...)`.
5. Rode `cmake --build build`. O CMake reconfigura sozinho.

## Regras

- O código comum fica **só** em `Utilitarios/`.
- Não faça commit de `.exe` nem da pasta `build/`. O `.gitignore` já cobre isso