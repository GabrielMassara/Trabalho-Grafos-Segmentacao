// Testes da IFT (Dijkstra com varias origens).
// Rodar de dentro da pasta "Letra C": ./testeIFT.exe
//
//  1. fsum e fmax (SOMA e MAXIMO) em grafos pequenos com resposta conhecida
//  2. desempate FIFO entre sementes e entre vertices com custos iguais (independente dos ids)
//  3. comparador da fila (Min-Heap com desempate FIFO)
//  4. entradas desatualizadas da fila e atualizacao dos mapas de custo, predecessor, raiz e rotulo
//  5. varias sementes (inclusive adjacentes e repetidas)
//  6. os pesos usados sao exatamente os pesos originais das arestas
//  7. comparacao com uma referencia ingenua (Bellman-Ford) em imagens aleatorias
//  8. nenhum arquivo do projeto cita o parametro de ajuste de pesos que foi removido

#include <iostream>
#include <fstream>
#include <sstream>
#include <random>
#include <cmath>
#include <limits>
#include <queue>
#include <algorithm>
#include <cctype>

#include <opencv2/core.hpp>

#include "Grafo.h"
#include "Imagem.h"
#include "Dijkstra.h"

using namespace std;
using namespace cv;

const double INFINITO = numeric_limits<double>::infinity();

int totalVerificacoes = 0;
int falhas = 0;
int puladas = 0;

// ---------------------------------------------------------------------------
// utilitarios dos testes
// ---------------------------------------------------------------------------

void verificar(bool condicao, const string& descricao) {
    totalVerificacoes++;
    if (!condicao) {
        falhas++;
        cout << "  FALHA: " << descricao << endl;
    }
}

bool iguais(double a, double b) {
    if (a == INFINITO || b == INFINITO) {
        return a == b;
    }
    return fabs(a - b) < 1e-9;
}

void verificarCustos(const vector<double>& obtido, const vector<double>& esperado, const string& descricao) {
    bool ok = obtido.size() == esperado.size();
    for (size_t i = 0; ok && i < esperado.size(); i++) {
        ok = iguais(obtido[i], esperado[i]);
    }
    verificar(ok, descricao);
}

void verificarVetor(const vector<int>& obtido, const vector<int>& esperado, const string& descricao) {
    verificar(obtido == esperado, descricao);
}

struct ArestaTeste {
    int u;
    int v;
    double peso;
};

// monta o grafo na ordem em que as arestas foram passadas (a ordem das arestas define a ordem da lista de adjacencia)
GrafoAdj montarGrafo(int n, vector<ArestaTeste> arestas) {
    Grafo grafo;
    grafo.numeroVertices = n;
    for (const ArestaTeste& a : arestas) {
        grafo.arestas.push_back({a.u, a.v, a.peso});
    }
    return construirListaAdjacencia(grafo);
}

// procura o peso do arco u -> v na lista de adjacencia (-1 se nao existir)
double pesoDoArco(const GrafoAdj& grafo, int u, int v) {
    for (const Vizinho& vizinho : grafo.adj[u]) {
        if (vizinho.v == v) {
            return vizinho.peso;
        }
    }
    return -1;
}

string nomeDaFuncao(FuncaoCusto funcao) {
    return funcao == FuncaoCusto::SOMA ? "fsum" : "fmax";
}

const FuncaoCusto FUNCOES[2] = {FuncaoCusto::SOMA, FuncaoCusto::MAXIMO};

// ---------------------------------------------------------------------------
// 1. fsum e fmax
// ---------------------------------------------------------------------------
void testeFuncoesDeCusto() {
    // grafo 1: 0 -2- 1 -3- 2 e a aresta direta 0 -10- 2
    GrafoAdj g1 = montarGrafo(3, {{0, 1, 2}, {1, 2, 3}, {0, 2, 10}});

    ResultadoIFT soma = executarIFT(g1, {0}, FuncaoCusto::SOMA);
    verificarCustos(soma.custo, {0, 2, 5}, "fsum: custos do grafo 1");
    verificarVetor(soma.predecessor, {-1, 0, 1}, "fsum: predecessores do grafo 1");

    ResultadoIFT maximo = executarIFT(g1, {0}, FuncaoCusto::MAXIMO);
    verificarCustos(maximo.custo, {0, 2, 3}, "fmax: custos do grafo 1");
    verificarVetor(maximo.predecessor, {-1, 0, 1}, "fmax: predecessores do grafo 1");

    // grafo 2: caminho 0-1-2-3 com pesos 1 e a aresta direta 0 -2- 3
    // fsum prefere a aresta direta (2 < 3); fmax prefere o caminho longo (maior peso 1 < 2)
    GrafoAdj g2 = montarGrafo(4, {{0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {0, 3, 2}});

    ResultadoIFT soma2 = executarIFT(g2, {0}, FuncaoCusto::SOMA);
    verificarCustos(soma2.custo, {0, 1, 2, 2}, "fsum: custos do grafo 2");
    verificarVetor(soma2.predecessor, {-1, 0, 1, 0}, "fsum: vertice 3 vem da aresta direta");

    ResultadoIFT maximo2 = executarIFT(g2, {0}, FuncaoCusto::MAXIMO);
    verificarCustos(maximo2.custo, {0, 1, 1, 1}, "fmax: custos do grafo 2");
    verificarVetor(maximo2.predecessor, {-1, 0, 1, 2}, "fmax: vertice 3 vem do caminho longo");

    // as sementes tem custo zero e os vertices sem caminho ficam com custo infinito
    GrafoAdj g3 = montarGrafo(4, {{0, 1, 4}});
    for (FuncaoCusto funcao : FUNCOES) {
        ResultadoIFT r = executarIFT(g3, {0}, funcao);
        verificar(r.custo[0] == 0, nomeDaFuncao(funcao) + ": custo da semente e zero");
        verificar(r.custo[2] == INFINITO && r.custo[3] == INFINITO, nomeDaFuncao(funcao) + ": vertices inalcancaveis ficam com custo infinito");
        verificar(r.predecessor[2] == -1 && r.raiz[2] == -1 && r.rotulo[2] == -1, nomeDaFuncao(funcao) + ": vertices inalcancaveis ficam sem predecessor, raiz e rotulo");
    }
}

// ---------------------------------------------------------------------------
// 2. desempate FIFO
// ---------------------------------------------------------------------------
void testeDesempateFIFO() {
    for (FuncaoCusto funcao : FUNCOES) {
        string f = nomeDaFuncao(funcao);

        // vertice 5 fica a custo 1 das duas sementes (9 e 2). Vence a semente que entrou primeiro na fila,
        // mesmo que o id dela seja o maior (um desempate por id escolheria a semente 2).
        GrafoAdj g = montarGrafo(10, {{9, 5, 1}, {5, 2, 1}});

        ResultadoIFT r = executarIFT(g, {9, 2}, funcao);
        verificar(r.predecessor[5] == 9 && r.raiz[5] == 9 && r.rotulo[5] == 0, f + ": sementes {9, 2}: o vertice 5 fica com a semente 9 (primeira inserida)");

        ResultadoIFT invertido = executarIFT(g, {2, 9}, funcao);
        verificar(invertido.predecessor[5] == 2 && invertido.raiz[5] == 2 && invertido.rotulo[5] == 0, f + ": sementes {2, 9}: o vertice 5 fica com a semente 2 (primeira inserida)");

        // o vertice 0 e alcancado por dois vertices (7 e 3) com o mesmo custo.
        // A aresta (10,7) vem antes de (10,3), entao o 7 entra na fila antes do 3 e deve ser processado primeiro,
        // mesmo com id maior.
        GrafoAdj g1 = montarGrafo(11, {{10, 7, 1}, {10, 3, 1}, {7, 0, 1}, {3, 0, 1}});
        ResultadoIFT r1 = executarIFT(g1, {10}, funcao);
        verificar(r1.predecessor[0] == 7, f + ": vertices empatados: o primeiro inserido (id 7) fica como predecessor do 0");
        verificar(r1.raiz[0] == 10 && r1.rotulo[0] == 0, f + ": raiz e rotulo do vertice 0 (ordem 7, 3)");

        // mesma estrutura com a ordem de insercao trocada: agora o primeiro inserido e o id 3
        GrafoAdj g2 = montarGrafo(11, {{10, 3, 1}, {10, 7, 1}, {3, 0, 1}, {7, 0, 1}});
        ResultadoIFT r2 = executarIFT(g2, {10}, funcao);
        verificar(r2.predecessor[0] == 3, f + ": vertices empatados: o primeiro inserido (id 3) fica como predecessor do 0");

        // custo igual nao troca o dono: o primeiro caminho encontrado e mantido
        verificar(r1.custo[0] == (funcao == FuncaoCusto::SOMA ? 2 : 1), f + ": custo do vertice 0 no empate");
    }
}

// ---------------------------------------------------------------------------
// 3. comparador da fila
// ---------------------------------------------------------------------------
void testeComparadorDaFila() {
    priority_queue<EntradaFila, vector<EntradaFila>, ComparadorFila> fila;

    // {custo, ordem de insercao, vertice}
    fila.push({5, 0, 9});
    fila.push({5, 1, 1});
    fila.push({3, 2, 7});
    fila.push({5, 3, 0});
    fila.push({3, 4, 2});

    vector<int> ordemDeSaida;
    while (!fila.empty()) {
        ordemDeSaida.push_back(fila.top().vertice);
        fila.pop();
    }

    // menor custo primeiro; custos iguais saem pela ordem de insercao (e nao pelo id do vertice)
    verificarVetor(ordemDeSaida, {7, 2, 9, 1, 0}, "comparador: menor custo e depois menor ordem de insercao");

    // entrada atualizada com custo menor passa na frente de uma entrada antiga do mesmo vertice
    priority_queue<EntradaFila, vector<EntradaFila>, ComparadorFila> fila2;
    fila2.push({10, 0, 4});
    fila2.push({2, 1, 4});
    verificar(fila2.top().custo == 2, "comparador: a entrada com custo melhorado sai antes da antiga");
}

// ---------------------------------------------------------------------------
// 4. entradas desatualizadas e atualizacao dos mapas
// ---------------------------------------------------------------------------
// Observacao: processar uma entrada desatualizada nao muda o resultado final (os custos finais ja sao menores),
// entao o descarte so aparece nos resultados de forma indireta: se alguma entrada antiga fosse aproveitada no
// lugar da atualizada, os custos, predecessores, raizes ou rotulos abaixo ficariam errados.
void testeEntradasDesatualizadas() {
    // vertice 1 e alcancado primeiro por uma aresta cara (0-1, peso 10) e depois por um caminho barato (0-2-1).
    // A entrada antiga (custo 10) continua na fila e precisa ser descartada.
    GrafoAdj g = montarGrafo(4, {{0, 1, 10}, {0, 2, 1}, {2, 1, 1}, {1, 3, 1}});

    ResultadoIFT soma = executarIFT(g, {0}, FuncaoCusto::SOMA);
    verificarCustos(soma.custo, {0, 2, 1, 3}, "fsum: custos apos a melhoria do vertice 1");
    verificarVetor(soma.predecessor, {-1, 2, 0, 1}, "fsum: predecessores apos a melhoria do vertice 1");
    verificarVetor(soma.raiz, {0, 0, 0, 0}, "fsum: raizes apos a melhoria");

    ResultadoIFT maximo = executarIFT(g, {0}, FuncaoCusto::MAXIMO);
    verificarCustos(maximo.custo, {0, 1, 1, 1}, "fmax: custos apos a melhoria do vertice 1");
    verificarVetor(maximo.predecessor, {-1, 2, 0, 1}, "fmax: predecessores apos a melhoria do vertice 1");

    // a melhoria tambem troca o dono do vertice: o 1 e alcancado primeiro pela semente 0 (custo 10)
    // e depois pela semente 4 (custo 2 pela soma, 1 pelo maximo)
    GrafoAdj g2 = montarGrafo(5, {{0, 1, 10}, {4, 2, 1}, {2, 1, 1}});
    for (FuncaoCusto funcao : FUNCOES) {
        string f = nomeDaFuncao(funcao);
        ResultadoIFT r = executarIFT(g2, {0, 4}, funcao);

        verificar(iguais(r.custo[1], funcao == FuncaoCusto::SOMA ? 2 : 1), f + ": custo do vertice 1 depois de trocar de semente");
        verificar(r.predecessor[1] == 2, f + ": predecessor do vertice 1 atualizado para 2");
        verificar(r.raiz[1] == 4, f + ": raiz do vertice 1 atualizada para 4");
        verificar(r.rotulo[1] == 1, f + ": rotulo do vertice 1 atualizado para 1");
        verificar(r.predecessor[2] == 4 && r.raiz[2] == 4 && r.rotulo[2] == 1, f + ": mapas do vertice 2");
        verificar(r.predecessor[0] == -1 && r.raiz[0] == 0 && r.rotulo[0] == 0, f + ": a semente 0 continua sendo raiz dela mesma");
    }
}

// ---------------------------------------------------------------------------
// 5. varias sementes
// ---------------------------------------------------------------------------
void testeVariasSementes() {
    // caminho 0-1-2-3-4-5-6 com pesos 1, 1, 5, 1, 1, 5 e sementes nos vertices 0 e 4
    GrafoAdj g = montarGrafo(7, {{0, 1, 1}, {1, 2, 1}, {2, 3, 5}, {3, 4, 1}, {4, 5, 1}, {5, 6, 5}});

    ResultadoIFT soma = executarIFT(g, {0, 4}, FuncaoCusto::SOMA);
    verificarVetor(soma.rotulo, {0, 0, 0, 1, 1, 1, 1}, "fsum: rotulos com duas sementes");
    verificarVetor(soma.raiz, {0, 0, 0, 4, 4, 4, 4}, "fsum: raizes com duas sementes");
    verificarCustos(soma.custo, {0, 1, 2, 1, 0, 1, 6}, "fsum: custos com duas sementes");
    verificarVetor(soma.predecessor, {-1, 0, 1, 4, -1, 4, 5}, "fsum: predecessores com duas sementes");

    ResultadoIFT maximo = executarIFT(g, {0, 4}, FuncaoCusto::MAXIMO);
    verificarVetor(maximo.rotulo, {0, 0, 0, 1, 1, 1, 1}, "fmax: rotulos com duas sementes");
    verificarVetor(maximo.raiz, {0, 0, 0, 4, 4, 4, 4}, "fmax: raizes com duas sementes");
    verificarCustos(maximo.custo, {0, 1, 1, 1, 0, 1, 5}, "fmax: custos com duas sementes");
    verificarVetor(maximo.predecessor, {-1, 0, 1, 4, -1, 4, 5}, "fmax: predecessores com duas sementes");

    // sementes vizinhas ligadas por aresta de peso zero: cada uma continua sendo a raiz dela mesma
    GrafoAdj g2 = montarGrafo(2, {{0, 1, 0}});
    for (FuncaoCusto funcao : FUNCOES) {
        ResultadoIFT r = executarIFT(g2, {0, 1}, funcao);
        verificarVetor(r.rotulo, {0, 1}, nomeDaFuncao(funcao) + ": sementes vizinhas com peso zero mantem os rotulos");
        verificarVetor(r.predecessor, {-1, -1}, nomeDaFuncao(funcao) + ": sementes vizinhas continuam sem predecessor");
    }

    // semente repetida e ignorada; o rotulo e o indice da primeira ocorrencia
    // (o vertice 1 empata entre as sementes 0 e 2 e fica com a primeira inserida)
    GrafoAdj g3 = montarGrafo(3, {{0, 1, 1}, {1, 2, 1}});
    for (FuncaoCusto funcao : FUNCOES) {
        ResultadoIFT r = executarIFT(g3, {0, 0, 2}, funcao);
        verificarVetor(r.rotulo, {0, 0, 2}, nomeDaFuncao(funcao) + ": semente repetida ignorada, rotulo = indice no vetor de sementes");
    }
}

// ---------------------------------------------------------------------------
// 6. pesos originais
// ---------------------------------------------------------------------------
void testePesosOriginais() {
    // imagem em cinza 2x2: [[0, 10], [20, 50]]  ->  vertices 0 1 / 2 3
    Mat cinza(2, 2, CV_8UC1);
    cinza.at<uchar>(0, 0) = 0;
    cinza.at<uchar>(0, 1) = 10;
    cinza.at<uchar>(1, 0) = 20;
    cinza.at<uchar>(1, 1) = 50;

    Grafo grafoCinza = construirGrafoEscalaCinza(cinza);
    GrafoAdj adjCinza = construirListaAdjacencia(grafoCinza);

    verificar(grafoCinza.arestas.size() == 4 && adjCinza.numeroArcos() == 8, "cinza: 4 arestas viram 8 arcos");
    // diferenca absoluta entre as intensidades, sem nenhum acrescimo
    verificar(pesoDoArco(adjCinza, 0, 1) == 10 && pesoDoArco(adjCinza, 1, 0) == 10, "cinza: peso 0-1 igual a diferenca absoluta (10)");
    verificar(pesoDoArco(adjCinza, 0, 2) == 20 && pesoDoArco(adjCinza, 2, 0) == 20, "cinza: peso 0-2 igual a diferenca absoluta (20)");
    verificar(pesoDoArco(adjCinza, 1, 3) == 40 && pesoDoArco(adjCinza, 3, 1) == 40, "cinza: peso 1-3 igual a diferenca absoluta (40)");
    verificar(pesoDoArco(adjCinza, 2, 3) == 30 && pesoDoArco(adjCinza, 3, 2) == 30, "cinza: peso 2-3 igual a diferenca absoluta (30)");

    // imagem colorida 1x2: (0,0,0) e (3,4,0) -> distancia euclidiana 5
    Mat colorida(1, 2, CV_8UC3);
    colorida.at<Vec3b>(0, 0) = Vec3b(0, 0, 0);
    colorida.at<Vec3b>(0, 1) = Vec3b(3, 4, 0);

    GrafoAdj adjColorida = construirListaAdjacencia(construirGrafoColorida(colorida));
    verificar(iguais(pesoDoArco(adjColorida, 0, 1), 5.0) && iguais(pesoDoArco(adjColorida, 1, 0), 5.0), "colorida: peso igual a distancia euclidiana (5)");

    // imagens aleatorias: todo arco tem exatamente o peso da aresta que o originou
    mt19937 gerador(7);
    for (int t = 0; t < 20; t++) {
        Mat imagem(3 + gerador() % 5, 3 + gerador() % 5, (t % 2 == 0) ? CV_8UC3 : CV_8UC1);
        randu(imagem, Scalar::all(0), Scalar::all(256));

        Grafo grafo = (t % 2 == 0) ? construirGrafoColorida(imagem) : construirGrafoEscalaCinza(imagem);
        GrafoAdj adj = construirListaAdjacencia(grafo);

        bool ok = adj.numeroArcos() == 2LL * grafo.arestas.size();
        for (const Aresta& aresta : grafo.arestas) {
            ok = ok && pesoDoArco(adj, aresta.u, aresta.v) == aresta.peso && pesoDoArco(adj, aresta.v, aresta.u) == aresta.peso;
        }
        verificar(ok, "imagem aleatoria " + to_string(t) + ": pesos dos arcos iguais aos das arestas");
    }
}

// ---------------------------------------------------------------------------
// 7. comparacao com Bellman-Ford
// ---------------------------------------------------------------------------
void testeContraReferencia() {
    mt19937 gerador(123);
    int casosComFalha = 0;

    for (int teste = 0; teste < 300; teste++) {
        int linhas = 2 + gerador() % 7;
        int colunas = 2 + gerador() % 7;
        bool colorida = (teste % 2 == 0);

        // imagem aleatoria
        Mat imagem(linhas, colunas, colorida ? CV_8UC3 : CV_8UC1);
        randu(imagem, Scalar::all(0), Scalar::all(256));

        Grafo grafoImagem = colorida ? construirGrafoColorida(imagem) : construirGrafoEscalaCinza(imagem);
        GrafoAdj grafo = construirListaAdjacencia(grafoImagem);
        int n = grafo.numeroVertices;

        // de 1 a 4 sementes aleatorias
        int qtdSementes = 1 + gerador() % 4;
        vector<int> sementes;
        for (int k = 0; k < qtdSementes; k++) {
            sementes.push_back(gerador() % n);
        }

        for (FuncaoCusto funcao : FUNCOES) {
            ResultadoIFT r = executarIFT(grafo, sementes, funcao);

            // referencia: Bellman-Ford com varias origens
            vector<double> referencia(n, INFINITO);
            for (int semente : sementes) {
                referencia[semente] = 0;
            }

            bool mudou = true;
            while (mudou) {
                mudou = false;
                for (int u = 0; u < n; u++) {
                    if (referencia[u] == INFINITO) {
                        continue;
                    }
                    for (const Vizinho& vizinho : grafo.adj[u]) {
                        double novo = (funcao == FuncaoCusto::SOMA)
                            ? referencia[u] + vizinho.peso
                            : max(referencia[u], vizinho.peso);

                        if (novo < referencia[vizinho.v] - 1e-12) {
                            referencia[vizinho.v] = novo;
                            mudou = true;
                        }
                    }
                }
            }

            bool ok = true;
            for (int v = 0; v < n && ok; v++) {
                // o custo precisa ser igual ao da referencia
                if (!iguais(r.custo[v], referencia[v])) {
                    ok = false;
                }

                // consistencia da floresta
                int pai = r.predecessor[v];
                if (pai == -1) {
                    // so as sementes nao tem pai
                    if (r.custo[v] != 0 || r.raiz[v] != v) {
                        ok = false;
                    }
                } else {
                    double w = pesoDoArco(grafo, pai, v);
                    double esperado = (funcao == FuncaoCusto::SOMA) ? r.custo[pai] + w : max(r.custo[pai], w);

                    if (!iguais(esperado, r.custo[v])) {
                        ok = false;
                    }
                    if (r.raiz[v] != r.raiz[pai] || r.rotulo[v] != r.rotulo[pai]) {
                        ok = false;
                    }
                }

                if (r.rotulo[v] < 0 || sementes[r.rotulo[v]] != r.raiz[v]) {
                    ok = false;
                }
            }

            if (!ok) {
                casosComFalha++;
                cout << "  FALHA no caso aleatorio " << teste << " (" << nomeDaFuncao(funcao) << ")" << endl;
            }
        }
    }

    verificar(casosComFalha == 0, "600 casos aleatorios (300 imagens x fsum/fmax) iguais ao Bellman-Ford");
}

// ---------------------------------------------------------------------------
// 8. ausencia do parametro removido
// ---------------------------------------------------------------------------
string minusculas(string texto) {
    for (char& c : texto) {
        c = tolower((unsigned char)c);
    }
    return texto;
}

// a palavra e montada aqui para este arquivo de teste tambem nao conter o termo
const string PARAMETRO_REMOVIDO = string("be") + "ta";

// procura o parametro removido em um arquivo; se o arquivo nao abrir (programa rodado de outra pasta), o teste e pulado
void procurarParametroRemovido(const string& caminho, bool somenteCabecalho = false) {
    ifstream arquivo(caminho);
    if (!arquivo.is_open()) {
        puladas++;
        cout << "  pulado (arquivo nao encontrado a partir da pasta atual): " << caminho << endl;
        return;
    }

    string linha;
    string conteudo;
    while (getline(arquivo, linha)) {
        conteudo += linha + "\n";
        if (somenteCabecalho) {
            break;
        }
    }

    verificar(minusculas(conteudo).find(PARAMETRO_REMOVIDO) == string::npos, "sem referencia ao parametro removido em " + caminho);
}

void testeSemParametroRemovido() {
    procurarParametroRemovido("../Utilitarios/Dijkstra.h");
    procurarParametroRemovido("../Utilitarios/Dijkstra.cpp");
    procurarParametroRemovido("segmentacaoGrupo.cpp");
    procurarParametroRemovido("README.md");
    procurarParametroRemovido("../README.md");
    procurarParametroRemovido("../CMakeLists.txt");
    // so o cabecalho do CSV (as linhas de dados nao tem a coluna)
    procurarParametroRemovido("images/saida/resultados.csv", true);
}

// ---------------------------------------------------------------------------
void executar(const string& nome, void (*teste)()) {
    int falhasAntes = falhas;
    teste();
    cout << (falhas == falhasAntes ? "[ok]     " : "[FALHOU] ") << nome << endl;
}

int main() {
    executar("fsum e fmax em grafos com resposta conhecida", testeFuncoesDeCusto);
    executar("desempate FIFO", testeDesempateFIFO);
    executar("comparador da fila (Min-Heap com FIFO)", testeComparadorDaFila);
    executar("entradas desatualizadas e atualizacao dos mapas", testeEntradasDesatualizadas);
    executar("varias sementes", testeVariasSementes);
    executar("pesos originais das arestas", testePesosOriginais);
    executar("comparacao com Bellman-Ford (aleatorio)", testeContraReferencia);
    executar("sem referencia ao parametro removido", testeSemParametroRemovido);

    cout << totalVerificacoes << " verificacoes, " << falhas << " falhas, " << puladas << " puladas" << endl;

    return falhas == 0 ? 0 : 1;
}
