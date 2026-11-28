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

