#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "../src/similaridade.h"
#include "../src/recomendacao.h"
#include "../src/similaridadeCsr.h"

using namespace std;
namespace py = pybind11;

ListaCompras configura_lista(
    const vector<list<int>> &list_compras,
    const vector<string> &vector_clientes,
    const map<string, int> &map_clientes,
    int n_produtos
) {
    ListaCompras lista;
    lista.vectorClientes = vector_clientes;
    lista.mapClientes = map_clientes;
    lista.vectorProdutos.resize(n_produtos);

    lista.listaCompras.resize(lista_compras.size());
    for (int = 0; i < list_compras.size(); i++) {
        for (int p : list_compras[i]) {
            lista.listaCompras[i].push_back(p);
        }
    }

    return lista;
}

// tem q converter os malloc pra vector pra conseguir usar direito

vector<vector<float>> ponteiro_pra_vetor(float **matriz, int n) {
    vector<vector<float>> vetor(n, vector<float>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            vetor[i][j] = matriz[i][j];
        }
    }
    return vetor;
}

float **vetor_para_ponteiro(const vector<vector<float>> &vetor, int n) {
    float *matriz = (float **) malloc(n * sizeof(float *));
    for (int i = 0; i < n; i++) {
        matriz[i] = (float *) malloc(n * sizeof(float));
        for (int j = 0; j < n; j++) {
            matriz[i][j] = (float)vetor[i][j];
        }
    }
    return matriz;
}



vector<vector<float>> cria_similaridade(
    const vector<list<int>> &list_compras,
    const vector<string> &vector_clientes,
    int n_produtos,
    int algoritmo
) {
    ListaCompras lista = configura_lista(list_compras, vector_clientes, n_produtos);
    int clientes = (int)lista.vectorClientes.size();

    int alg;
    if (algoritmo == 0) {
        alg = ALGORITMO_PADRAO;
    } else {
        alg = ALGORITMO_ADAPTADO;
    }

    float **similaridade = dizSimilaridadeEficiente(&lista, alg);

    vector<vector<float>> sim = ponteiro_pra_vetor(similaridade, clientes);
    liberdadeMatrizFloat(similaridade, clientes);

    return sim;
}

void exibe_similaridade(
    const vector<list<int>> &list_compras,
    const vector<string> &vector_clientes,
    int n_produtos,
    const vector<vector<float>> &matriz_similaridade,
    int cliente
) {
    ListaCompras lista = configura_lista(list_compras, vector_clientes, n_produtos);
    int clientes = (int)lista.vectorClientes.size();
    float **similaridade = vetor_pra_ponteiro(matriz_similaridade, clientes);

    int match = matchClientes(similaridade, cliente, &lista);
    if (match == -1) {
        printf("Nao ha similaridade.\n");
    } else {
        printf("Cliente mais similar: %d, com similaridade = %.3f\n",
               match, dizSimilaridade(similaridade, cliente, match, &lista));
    }

    liberdadeMatrizFloat(similaridade, clientes);
}

void exibe_similaridade_csr(
    const vector<list<int>> &list_compras,
    const vector<string> &vector_clientes,
    int n_produtos,
    int cliente
) {
    ListaCompras lista = configura_lista(list_compras, vector_clientes, n_produtos);

    testarSimilaridadeCSR(&lista, cliente);
}

void compara_tempo(
    const vector<list<int>> &lista_compras,
    const vector<string> &vetor_clientes,
    int n_produtos
) {
    ListaCompras lista = configura_lista(list_compras, vetor_clientes, n_produtos);

    testarEficiencia(&lista);
}

void compara_tempo_csr(
    const vector<list<int>> &lista_compras,
    const vector<string> &vector_clientes,
    int n_produtos
) {
    ListaCompras lista = configura_lista(list_compras, vetor_clientes, n_produtos);

    testarEficienciaCSR(&lista);
    testarMemoriaCSR(&lista);
}

PYBIND11_MODULE(sistema_recomendacao, modulo) {
    modulo.doc() = "Sistema de Recomendacao - integracao Python-C++";
    
    modulo.def("cria_similaridade", &cria_similaridade,
        "Constroi a matriz de similaridade (0 = algoritmo padrao, 1 = algoritmo adaptado) e retorna como lista de listas.");

    modulo.def("exibe_similaridade", &exibe_similaridade,
        "Usa a matriz de similaridade pronta e exibe o cliente mais parecido com o cliente enviado.");

    modulo.def("exibe_similaridade_csr", &exibe_similaridade_csr,
        "Constroi a similaridade em CSR e exibe o cliente mais parecido com o cliente enviado.");

    modulo.def("compara_tempo", &compara_tempo,
        "Compara tempo de execucao do algoritmo padrao com o adaptado.");

    modulo.def("compara_tempo_csr", &compara_tempo_csr,
        "Compara tempo (padrao, adaptado, CSR) e memoria (densa x CSR).");
}
