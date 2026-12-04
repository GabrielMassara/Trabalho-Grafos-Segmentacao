cmake_minimum_required(VERSION 3.16)
project(TrabalhoGrafos CXX)

set(CMAKE_CXX_STANDARD 20)          # Usa C++20 para a inicialização do grafo em Kruskal.cpp
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_library(utilitarios STATIC
    Utilitarios/Kruskal.cpp
    Utilitarios/Imagem.cpp
    Utilitarios/Dijkstra.cpp)
target_include_directories(utilitarios PUBLIC Utilitarios)
target_link_libraries(utilitarios PUBLIC ${OpenCV_LIBS})

# Letra B
add_executable(letraB "Letra B/segmentacaoGrupo.cpp")
target_link_libraries(letraB PRIVATE utilitarios ${OpenCV_LIBS})
set_target_properties(letraB PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_SOURCE_DIR}/Letra B>")

# Letra C
add_executable(letraC "Letra C/segmentacaoGrupo.cpp")
target_link_libraries(letraC PRIVATE utilitarios ${OpenCV_LIBS})
set_target_properties(letraC PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_SOURCE_DIR}/Letra C>")

# Teste da IFT com comparação dos custos usando Bellman-Ford
add_executable(testeIFT "Letra C/testeIFT.cpp")
target_link_libraries(testeIFT PRIVATE utilitarios ${OpenCV_LIBS})
set_target_properties(testeIFT PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_SOURCE_DIR}/Letra C>")

# Letra A: segmentação com um limite que depende de cada grupo
add_library(felzenszwalb STATIC "Letra A/Felzenszwalb.cpp")
target_include_directories(felzenszwalb PUBLIC "Letra A")
target_link_libraries(felzenszwalb PUBLIC utilitarios)

add_executable(letraA "Letra A/segmentacaoGrupo.cpp")
target_link_libraries(letraA PRIVATE felzenszwalb)

add_executable(testeFelzenszwalb "Letra A/testeFelzenszwalb.cpp")
target_link_libraries(testeFelzenszwalb PRIVATE felzenszwalb)

enable_testing()
add_test(NAME testeFelzenszwalb COMMAND testeFelzenszwalb)
add_test(NAME testeIFT COMMAND testeIFT)
set_tests_properties(testeIFT PROPERTIES WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/Letra C")
