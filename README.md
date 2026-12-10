# 🌳 Comparação entre ABB Iterativa e ABB Recursiva

> 2º Trabalho de Projeto e Análise de Algoritmos (PAA) — Comparação experimental entre as implementações **iterativa** e **recursiva** de Árvores Binárias de Busca (ABB).

![Badge C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Badge Python](https://img.shields.io/badge/Gráficos-Python-3776AB?logo=python&logoColor=white)
![Badge Topic](https://img.shields.io/badge/Topic-Estruturas%20de%20Dados-orange)
![Badge Academic](https://img.shields.io/badge/Type-Academic%20Project-blue)

## 📖 Sobre o Projeto

Este projeto foi desenvolvido como o **2º Trabalho da disciplina de Projeto e Análise de Algoritmos (PAA)**. O objetivo é implementar em **C++** as operações de uma **Árvore Binária de Busca (ABB)** de duas formas, **iterativa** e **recursiva**, e comparar experimentalmente o desempenho de cada abordagem em diferentes cenários de entrada.

A análise busca evidenciar, na prática, as diferenças entre as duas implementações, como tempo de execução e consumo de memória (pilha de chamadas), e como o formato da árvore (balanceada ou degenerada) influencia o resultado. Os gráficos comparativos são gerados em **Python**.

Os resultados completos, gráficos e conclusões estão no [`Relatório.pdf`](./Relat%C3%B3rio.pdf). O enunciado original está em [`2º_Trabalho_de_PAA_2026.pdf`](./2%C2%BA_Trabalho_de_PAA_2026.pdf).

## 📂 Estrutura do Projeto

```bash
Comparacao-entre-ABB-iterativa-e-ABB-recursiva/
├── src/
│   ├── ABB_Iterativa.cpp             # Implementação iterativa da ABB
│   ├── ABB_Recursiva.cpp             # Implementação recursiva da ABB
│   ├── main.cpp                      # Programa principal (execução dos testes/benchmarks)
│   ├── main                          # Executável compilado
│   └── gerar_graficos.py             # Geração dos gráficos a partir das saídas
├── Entradas Árvores/                 # Arquivos de entrada usados para construir as árvores nos testes
├── Saidas/                           # Resultados dos testes (dados brutos, tempos de execução)
├── Graficos/                         # Gráficos comparativos gerados
├── 2º_Trabalho_de_PAA_2026.pdf       # Enunciado do trabalho
├── Relatório.pdf                     # Relatório com a análise comparativa e conclusões
└── README.md                         # Esta documentação
```

## 🧪 Cenários Avaliados

Os testes comparam as duas implementações com diferentes conjuntos de entrada (disponíveis em `Entradas Árvores/`), como:

* **Chaves aleatórias:** árvore aproximadamente balanceada (caso médio);
* **Chaves em ordem crescente ou decrescente:** árvore degenerada, que se comporta como uma lista encadeada (pior caso);
* **Diferentes tamanhos de entrada:** para observar como cada abordagem escala.

Os resultados de cada execução são salvos em `Saidas/` e servem de base para os gráficos em `Graficos/`.

## 🚀 Como Executar

**Pré-requisitos:** compilador `g++` com suporte a C++17 e Python 3 (com `matplotlib`) para os gráficos.

1.  **Clone o repositório:**
    ```bash
    git clone https://github.com/yVinicin/Comparacao-entre-ABB-iterativa-e-ABB-recursiva.git
    cd Comparacao-entre-ABB-iterativa-e-ABB-recursiva
    ```

2.  **Compile o programa:**
    ```bash
    g++ -O2 src/main.cpp -o src/main
    ```

3.  **Execute os testes:**
    ```bash
    ./src/main
    ```
    Os resultados são gravados em `Saidas/`.

4.  **Gere os gráficos:**
    ```bash
    python3 src/gerar_graficos.py
    ```
    Os gráficos são salvos em `Graficos/`.

## 📈 Complexidade da ABB

| Operação | Caso médio (árvore balanceada) | Pior caso (árvore degenerada) |
|---|---|---|
| Busca | $O(\log N)$ | $O(N)$ |
| Inserção | $O(\log N)$ | $O(N)$ |
| Remoção | $O(\log N)$ | $O(N)$ |

Ambas as implementações têm a mesma complexidade assintótica. A diferença prática está nas constantes de tempo e no uso de memória: a versão recursiva consome espaço na pilha de chamadas ($O(h)$, com $h$ a altura da árvore) e pode causar *stack overflow* em árvores muito profundas, enquanto a iterativa usa espaço auxiliar constante nas operações de busca e inserção.
