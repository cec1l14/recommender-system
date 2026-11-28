from dataclasses import dataclass
from pathlib import Path
import pandas as pd

@dataclass

class ListaCompras:
    vector_clientes = []
    map_clientes = {}
    vector_produtos = []
    map_produtos = {}
    lista_compras = []


def testar_lista_compras(lista, codigos):
    for i in range(3):
        print(f"Cliente {codigos[i]}:")

        if codigos[i] not in lista.map_clientes:
            print("Cliente não encontrado.")
        else:
            indice = lista.map_clientes[codigos[i]]
            for p in lista.list_compras[indice]:
                print(lista.vector_produtos[p])
