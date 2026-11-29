from pathlib import Path
import pandas as pd

class ListaCompras:
    def __init__(self):
        self.vector_clientes = []
        self.map_clientes = {}
        self.vector_produtos = []
        self.map_produtos = {}
        self.lista_compras = []

def leitura_CSV(caminho_arquivo, lista: ListaCompras):

    caminho = Path(caminho_arquivo)

    if not caminho.exists():
        print("Erro ao abrir o arquivo")
        return 1

    df = pd.read_csv(caminho, dtype=str, on_bad_lines="skip") # descarte das linhas corrompidas, mesmo padrão do código em C

    clientes = df["COD_CLIENTE"].values
    produtos = df["COD_PRODUTO"].values
    nomes = df["NOME_PRODUTO"].values

    for i in range(len(df)):
        cliente = clientes[i]
        produto = produtos[i]
        nome = nomes[i]

        if cliente not in lista.map_clientes:
            lista.map_clientes[cliente] = len(lista.vector_clientes)
            lista.vector_clientes.append(cliente)
            lista.lista_compras.append([])

        if produto not in lista.map_produtos:
            lista.map_produtos[produto] = len(lista.vector_produtos)
            lista.vector_produtos.append(nome) 

        indice_cliente = lista.map_clientes[cliente]
        indice_produto = lista.map_produtos[produto]

        if indice_produto not in lista.lista_compras[indice_cliente]:
            lista.lista_compras[indice_cliente].append(indice_produto)
            # verificação de duplicatas também presente no listCompras.cpp

    return 0
    

def cria_dados_py(lista: ListaCompras):
    return (
        lista.lista_compras,
        lista.vector_clientes,
        lista.map_clientes,
        lista.vector_produtos,
    )

def testar_lista_compras(lista: ListaCompras, codigos):
    for codigo in codigos:
        print(f"Cliente {codigo}:")

        if codigo not in lista.map_clientes:
            print("Cliente nao encontrado.")
        else:
            indice = lista.map_clientes[codigo]
            for produto in lista.lista_compras[indice]:
                print(lista.vector_produtos[produto])
