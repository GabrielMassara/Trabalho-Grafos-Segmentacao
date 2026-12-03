cmake_minimum_required(VERSION 3.16)
project(TrabalhoGrafos CXX)

set(CMAKE_CXX_STANDARD 20)          # o Kruskal.cpp precisa do C++20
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

# Teste do Dijkstra/IFT (compara com Bellman-Ford)
add_executable(testeIFT "Letra C/testeIFT.cpp")
target_link_libraries(testeIFT PRIVATE utilitarios ${OpenCV_LIBS})
set_target_properties(testeIFT PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_SOURCE_DIR}/Letra C>")
