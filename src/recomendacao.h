#ifndef RECOMENDACAO_H
#define RECOMENDACAO_H

#include "listaCompras.h"
#include "similaridadeCsr.h"
#include "similaridade.h"

using namespace std;

typedef struct{
    int produto; // acho melhor guardar como int!
    float rank;
} Ranking;

enum { RECOMENDACAO_PADRAO, RECOMENDACAO_ADAPTADA, RECOMENDACAO_CSR };

int *criaListaVizinhos(float **matrizSimilaridade, int cliente, int *numVizinhos, ListaCompras *lista);
Ranking *criaVetorRanqueamento(ListaCompras *lista);
void dizRank(Ranking *rank, float **matrizSimilaridade, int cliente, int *listaVizinhos, int numVizinhos, ListaCompras *lista);
void dizRankCSR(Ranking *rank, CSR &matrizSimilaridade, int cliente, ListaCompras *lista);
bool comparaRank(const Ranking &a, const Ranking &b);
Ranking *criaListaCandidatos(Ranking *rank, int *numCandidatos, ListaCompras *lista);
vector<int> recomendaProdutos(float **matrizSimilaridade, int cliente, int k, ListaCompras *lista);
vector<int> recomendaProdutosCSR(CSR &matrizSimilaridade, int cliente, int k, ListaCompras *lista);
void testarRecomendacao(ListaCompras *lista, int k, char *codigos[], int modo);

#endif 
