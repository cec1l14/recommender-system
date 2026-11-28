#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "../src/similaridade.h"
#include "../src/recomendacao.h"
#include "../src/similaridadeCsr.h"

using namespace std;
namespace py = pybind11;

ListaCompras ajeita_lista(
    const vector<list<int>> &lista_compras,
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

void compara_tempos(
    const vector<list<int>> &lista_compras,
    const vector<string> &vetor_clientes,
    int n_produtos
) {
    ListaCompras lista = ajeita_lista(list_compras, vetor_clientes, n_produtos);

    testarEficiencia(&lista);
}

void compara_tempos_csr(
    const vector<list<int>> &lista_compras,
    const vector<string> &vector_clientes,
    int n_produtos
) {
    ListaCompras lista = ajeita_lista(list_compras, vetor_clientes, n_produtos);

    testarEficienciaCSR(&lista);
    testarMemoriaCSR(&lista);
}
