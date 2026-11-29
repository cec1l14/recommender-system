#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "../src/similaridade.h"
#include "../src/recomendacao.h"
#include "../src/similaridadeCsr.h"

using namespace std;
namespace py = pybind11;

// transforma os vetores de string em vetores de ponteiros pra fazer as funcoes do c++ funcionarem

void testar_lista_compras(ListaCompras &lista, vector<string> codigos) {
    vector<char *> ponteiros;
    for (string &codigo : codigos) {
        ponteiros.push_back(&codigo[0]);
    }
    testarListaCompras(&lista, &ponteiros[0]);
}

void testar_recomendacao(ListaCompras &lista, int k, vector<string> codigos, int modo) {
    vector<char *> ponteiros;
    for (string &codigo : codigos) {
        ponteiros.push_back(&codigo[0]);
    }
    testarRecomendacao(&lista, k, &ponteiros[0], modo);
}

PYBIND11_MODULE(meu_solver, modulo) {
    modulo.doc() = "Sistema de Recomendacao - integracao Python-C++";

    modulo.def("testar_lista_compras", &testar_lista_compras,
        "Exibe os produtos comprados para cada um dos 3 codigos de cliente.");

    modulo.def("testar_similaridade", &testarSimilaridade,
        "Mostra o cliente mais similar ao cliente de indice informado.");

    modulo.def("testar_recomendacao", &testar_recomendacao,
        "Mostra os k produtos mais bem recomendados para cada um dos 3 codigos de cliente.");

    modulo.def("testar_eficiencia", &testarEficiencia,
        "Compara o tempo do algoritmo padrao com o adaptado.");

    modulo.def("testar_similaridade_csr", &testarSimilaridadeCSR,
        "Mostra o cliente mais similar ao cliente de indice informado, usando CSR.");

    modulo.def("testar_eficiencia_csr", &testarEficienciaCSR,
        "Compara o tempo do algoritmo padrao, do adaptado e da matriz CSR.");

    modulo.def("testar_memoria_csr", &testarMemoriaCSR,
        "Compara a memoria da matriz de compras densa com a CSR.");
}
