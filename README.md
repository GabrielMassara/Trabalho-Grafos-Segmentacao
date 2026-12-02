 Trabalho de Grafos: Segmentação de Imagens

## Estrutura

```
Utilitarios/     código comum (Grafo, Kruskal, UnionFind)
Letra B/         segmentacaoGrupo.cpp + images/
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