# Sistema de Recomendação

Projeto de Programação Estruturada (Ciência de Dados e Inteligência Artificial, UFPB), em C, com recuros de C++ e Python (etapa final).
Em suma, o sistema recomenda produtos a um cliente a partir do que clientes parecidos com ele compraram, por meio de uma filtragem colaborativa baseada em usuário.

## Estrutura do projeto

```
recommender-system/
├── README.md
├── LICENSE
├── src/
│   ├── main.cpp
│   ├── listaCompras.cpp
│   ├── similaridade.cpp
│   ├── similaridadeCsr.cpp
│   └── recomendacao.cpp
├── include/
│   ├── listaCompras.h
│   ├── similaridade.h
│   ├── similaridadeCsr.h
│   └── recomendacao.h
├── data/
│   └── dados_venda_cluster_*.csv
├── docs/
│   └── aula.md
└── integracao/
    ├── main.py
    ├── leitura_e_execucao.py
    ├── solver.cpp
    └── setup.py
```

## Compilar

```bash
git clone https://github.com/cec1l14/recommender-system.git
cd recommender-system
g++ -std=c++11 -o a.exe src/*.cpp
```

## Executar

```bash
.\a.exe 1 <cod1> <cod2> <cod3> <arquivo.csv>        
.\a.exe 2 <indice> <arquivo.csv>                   
.\a.exe 3 <modo> <k> <cod1> <cod2> <cod3> <arquivo.csv>
.\a.exe 4 <arquivo.csv>
.\a.exe 5 <indice> <arquivo.csv>                             
```

## Exemplos

### Lista de Compras

Produtos comprados por 3 clientes, pelos códigos originais:

```bash
.\a.exe 1 99CL9Y01 9O6OSM01 99KKM901 data\dados_venda_cluster_1.csv
```

```
Cliente 99CL9Y01:
TABLET NB316 M7S 16GB QUAD CORE PRETO
PEN DRIVE 16GB PD688 TWIST ROSA MULTILASER
CAIXA AMPLIFICADA MCO-07 MULTI CONNECT
Cliente 9O6OSM01:
TABLET NB730 MINI MS50G PRATA/PRETO
PEN DRIVE 16GB PD688 TWIST ROSA MULTILASER
Cliente 99KKM901:
SMARTPHONE SAMSUNG GAL J2 CORE 16GB PRETO
RADIO RECEPTOR 2 FXS RM PFT22AC
PEN DRIVE 16GB PD688 TWIST ROSA MULTILASER
DVD D-15 KARAOKE MONDIAL
RADIO RECEPTOR 7 FXS RM PFT73AC
```

### Similaridade

Cliente mais parecido com o cliente de índice 0 (0 = comprou tudo o que ele comprou, 1 = nada em comum):

```bash
.\a.exe 2 0 data\dados_venda_cluster_1.csv
```

```
Cliente mais similar: 1, com similaridade = 0.667
```

### Recomendação

Os 3 produtos mais bem recomendados para cada um de 3 clientes. O `<modo>` escolhe como a matriz de similaridade é construída:

| Modo | Matriz de similaridade |
|---|---|
| `0` | densa, com o algoritmo padrão (usa a matriz transposta) |
| `1` | densa, com o algoritmo adaptado (sem a matriz transposta) |
| `2` | esparsa, no formato CSR |

Os três modos dão as mesmas recomendações. O que muda é o tempo e a memória usados para montar a matriz.

```bash
.\a.exe 3 0 3 99EIP501 99PXGH01 99BVWE01 data\dados_venda_cluster_1.csv
.\a.exe 3 1 3 99EIP501 99PXGH01 99BVWE01 data\dados_venda_cluster_1.csv
.\a.exe 3 2 3 99EIP501 99PXGH01 99BVWE01 data\dados_venda_cluster_1.csv
```

```
Cliente 99EIP501:
PEN DRIVE 16GB PD588 TWIST PRETO
PEN DRIVE 8GB PD587 TWIST PRETO
SUPORTE UNIV. BEDIN BU-25
Cliente 99PXGH01:
PEN DRIVE 16GB PD588 TWIST PRETO
SUPORTE TV UNIVERSAL LCD/LED 10 A 71 SBRUB750
PEN DRIVE 8GB PD687 TWIST ROSA
Cliente 99BVWE01:
SUPORTE TV UNIVERSAL LCD/LED 10 A 71 SBRUB750
PEN DRIVE 16GB PD588 TWIST PRETO
PEN DRIVE 8GB PD587 TWIST PRETO
```

Se algum código não existir no arquivo, é exibida a mensagem `Cliente nao encontrado.`

### Tempo dos algoritmos de similaridade

Compara o algoritmo padrão com o adaptado.

```bash
.\a.exe 4 data\dados_venda_cluster_1.csv
```

```
Algoritmo padrao:  0.326 segundos
Algoritmo adaptado: 0.156 segundos
```

### Matriz esparsa (CSR): similaridade, tempo e memória

Mostra o cliente mais similar ao cliente de índice informado, compara o tempo de construir a matriz de similaridade com o algoritmo padrão, com o adaptado e em formato CSR (que guarda só os valores diferentes de zero), e compara a memória da matriz de compras na forma densa e em CSR.

```bash
.\a.exe 5 0 data\dados_venda_cluster_1.csv
```

```
Cliente mais similar - comparacao
Cliente mais similar: 1, com similaridade = 0.667

Tempo de execucao - comparacao
Algoritmo padrao:    0.320 segundos
Algoritmo adaptado:  0.140 segundos
Matriz CSR:   0.078 segundos

Economia de memoria - comparacao
Matriz de compras densa: 0.521 MB
Matriz de compras CSR:   0.014 MB
Reducao: 37.6 vezes
```

## Integração Python-C++

Na etapa final, a leitura dos dados e a Lista de Compras são feitas em Python, e a similaridade e a recomendação continuam em C++. A ligação entre as duas linguagens é feita com a biblioteca [pybind11](https://github.com/pybind/pybind11).

| Arquivo | Função |
|---|---|
| `main.py` | lê os argumentos da linha de comando e escolhe a opção |
| `leitura_e_execucao.py` | lê os CSV e monta a Lista de Compras em Python |
| `solver.cpp` | liga o Python aos módulos de similaridade e recomendação em C++ |
| `setup.py` | compila o `solver.cpp` junto com os arquivos de `src/` no módulo `meu_solver` |

### Requisitos

- Python 3 (64 bits)
- Microsoft C++ Build Tools, com a opção *Desenvolvimento para desktop com C++*
- Bibliotecas Python:

```bash
pip install pybind11 
```

### Compilar

No **x64 Native Tools Command Prompt for VS**:

```bash
cd integracao
python setup.py build_ext --inplace
```

Se tudo estiver certo, é criado o arquivo `meu_solver.cp311-win_amd64.pyd` (o número muda conforme a versão do Python).

### Executar

As opções são as mesmas do programa em C++, com `python main.py` no lugar de `.\a.exe`. Os arquivos ficam em `..\data`, porque o comando é executado de dentro de `integracao`:

```bash
python main.py 1 99CL9Y01 9O6OSM01 99KKM901 ..\data\dados_venda_cluster_1.csv
python main.py 2 0 ..\data\dados_venda_cluster_1.csv
python main.py 3 2 3 99EIP501 99PXGH01 99BVWE01 ..\data\dados_venda_cluster_1.csv
python main.py 4 ..\data\dados_venda_cluster_1.csv
python main.py 5 0 ..\data\dados_venda_cluster_1.csv
```

Os resultados são os mesmos do programa em C++. Por exemplo, a opção 2 mostra:

```
Cliente mais similar: 1, com similaridade = 0.667
```

## Integrantes

| | Nome | GitHub |
|---|---|---|
| <img src="https://github.com/cec1l14.png" width="40"> | Cecília Candeia | [@cec1l14](https://github.com/cec1l14) |
| <img src="https://github.com/techteus.png" width="40"> | Matheus Fernandes | [@techteus](https://github.com/techteus) |

## Referências

CASAVELLA, Eduardo. Argumentos em linha de comando. **Linguagem C**, [S. l.], 30 maio 2012. Disponível em: https://linguagemc.com.br/argumentos-em-linha-de-comando/. Acesso em: 20 nov. 2026.

**IMPLEMENTAÇÃO de um sistema de recomendação**. [S. l.: s. n.], [2026?]. Material didático da disciplina de Programação Estruturada, Universidade Federal da Paraíba. 28 p. Documento em PDF.

JAKOB, Wenzel; RHINELANDER, Jason; MOLDOVAN, Dean. **pybind11**: seamless operability between C++11 and Python. 2017. Disponível em: https://github.com/pybind/pybind11. Acesso em: 29 nov. 2026.

LABPIB. **Algoritmos e Estruturas de Dados - USP - matrizes esparsas**. [S. l.]: YouTube, [2011?]. Playlist de vídeos. Disponível em: https://www.youtube.com/playlist?list=PLDE07C44D7E8F091A. Acesso em: 20 nov. 2026.
