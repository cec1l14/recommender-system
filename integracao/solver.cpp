/****
 * Implementação do módulo: solver (integração Python-C++)
 * Autores: Cecília Candeia e Matheus Fernandes
 * Data de Criação: 25/11/2026
 * Última alteração: 29/11/2026
 * Descrição Geral: faz o bind (ligação) com pybind11 entre o Python e os módulos de
 * similaridade e recomendação em C++ (Atividades 2, 3, 4 e 5).
 ****/

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <tuple>
#include <vector>
#include <list>
#include <string>
#include <map>
#include <ctime>

#include "../include/listaCompras.h"
#include "../include/similaridade.h"
#include "../include/similaridadeCsr.h"
#include "../include/recomendacao.h"

using namespace std;
namespace py = pybind11;

typedef tuple<vector<list<int>>, vector<string>, map<string, int>, vector<string>> DadosPy;

ListaCompras monta_lista(const DadosPy& dados) {
    ListaCompras listapy;
    listapy.listCompras    = get<0>(dados);
    listapy.vectorClientes = get<1>(dados);
    listapy.mapClientes    = get<2>(dados);
    listapy.vectorProdutos = get<3>(dados);
    return listapy;
}

void testar_similaridade(const DadosPy& dados, int cliente) {
    ListaCompras lista = monta_lista(dados);
    testarSimilaridade(&lista, cliente);
}

void testar_recomendacao(const DadosPy& dados, int k, vector<string> codigos, int modo) {
    ListaCompras lista = monta_lista(dados);

    vector<char *> ponteiros;
    for (int i = 0; i < codigos.size(); i++) {
        ponteiros.push_back(&codigos[i][0]);
    }

    testarRecomendacao(&lista, k, &ponteiros[0], modo);
}

void testar_eficiencia(const DadosPy& dados) {
    ListaCompras lista = monta_lista(dados);
    testarEficiencia(&lista);
}

void testar_similaridade_csr(const DadosPy& dados, int cliente) {
    ListaCompras lista = monta_lista(dados);
    testarSimilaridadeCSR(&lista, cliente);
}

void testar_eficiencia_csr(const DadosPy& dados) {
    ListaCompras lista = monta_lista(dados);
    testarEficienciaCSR(&lista);
}

void testar_memoria_csr(const DadosPy& dados) {
    ListaCompras lista = monta_lista(dados);
    testarMemoriaCSR(&lista);
}

PYBIND11_MODULE(meu_solver, modulo) {
    modulo.doc() = "Sistema de Recomendacao - integracao Python-C++";

    modulo.attr("RECOMENDACAO_PADRAO")   = (int)RECOMENDACAO_PADRAO;
    modulo.attr("RECOMENDACAO_ADAPTADA") = (int)RECOMENDACAO_ADAPTADA;
    modulo.attr("RECOMENDACAO_CSR")      = (int)RECOMENDACAO_CSR;

    modulo.def("testar_similaridade", &testar_similaridade,
        "Mostra o cliente mais similar ao cliente de indice informado.");

    modulo.def("testar_recomendacao", &testar_recomendacao,
        "Mostra os k produtos mais bem recomendados para cada codigo de cliente.");

    modulo.def("testar_eficiencia", &testar_eficiencia,
        "Compara o tempo do algoritmo padrao com o adaptado.");

    modulo.def("testar_similaridade_csr", &testar_similaridade_csr,
        "Mostra o cliente mais similar ao cliente de indice informado, usando CSR.");

    modulo.def("testar_eficiencia_csr", &testar_eficiencia_csr,
        "Compara o tempo do algoritmo padrao, do adaptado e da matriz CSR.");

    modulo.def("testar_memoria_csr", &testar_memoria_csr,
        "Compara a memoria da matriz de compras densa com a CSR.");
}
