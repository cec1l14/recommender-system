from dataclasses import dataclass
from pathlib import Path

@dataclass

class ListaCompras:
    def __init__(self):
        self.vector_clientes = []
        self.map_clientes = {}
        self.vector_produtos = []
        self.map_produtos = {}
        self.lista_compras = []

def leitura_CSV(caminho_arquivo: str, lista: ListaCompras):
    caminho = Path(caminho_arquivo)
    if not caminho.exists():
        print("Erro ao abrir o arquivo")
        return 1

    with caminho.open("r", encoding="utf-8") as f:
        for numero_linha, linha in enumerate(f, start=1):
            linha = linha.strip()
            if not linha or numero_linha == 1:  
                continue

            partes = linha.split(",", 3)
            if len(partes) != 4 or not partes[2].isdigit(): 
                continue

            cliente = partes[1]
            produto = partes[2]
            nome = partes[3]


            if cliente not in lista.map_clientes:
                lista.map_clientes[cliente] = len(lista.vector_clientes)
                lista.vector_clientes.append(cliente)
                lista.lista_compras.append([])

            if produto not in lista.map_produtos:
                lista.map_produtos[produto] = len(lista.vector_produtos)
                lista.vector_produtos.append(nome)

            indice_cliente = lista.map_clientes[cliente]
            indice_produto = lista.map_produtos[produto]

            if indice_produto not in lista.lista_compras[indice_cliente]:  # mesma ideia da duplicata em listaCompras.cpp
                lista.lista_compras[indice_cliente].append(indice_produto)

    return 0

def testar_lista_compras(lista: ListaCompras, codigos):
    for codigo in codigos:
        print(f"Cliente {codigo}:")

        if codigo not in lista.map_clientes:
            print("Cliente não encontrado.") # finalmente os acentos permitidos
        else:
            indice = lista.map_clientes[codigo]
            for produto in lista.lista_compras[indice]:
                print(lista.vector_produtos[produto])
