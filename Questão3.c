/*
    gcc -o questao3 "Questão3.c"
    ./questao3

    Problema:
    Dado um conjunto de cidades e rodovias direcionadas entre elas, determinar se é possível ir de qualquer cidade para qualquer outra cidade, ou seja, se o grafo é fortemente conexo.
    Solução:
    Utiliza o algoritmo de Kosaraju, que faz duas passadas de busca em profundidade (DFS):
    - A primeira DFS define a ordem de finalização dos vértices.
    - A segunda DFS, no grafo transposto, identifica as componentes fortemente conexas.
    Se houver apenas uma componente fortemente conexa, o grafo é fortemente conexo.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CIDADES 10005
#define MAX_ARESTAS 100

typedef struct {
    int adjacentes[MAX_CIDADES][MAX_ARESTAS];
    int quantidade_adjacentes[MAX_CIDADES];
    int total_cidades;
} Grafo;

Grafo grafo_original, grafo_transposto;
int visitado[MAX_CIDADES];
int pilha_finalizacao[MAX_CIDADES];
int topo_pilha;

// Inicializa o grafo com o número de cidades
void inicializarGrafo(Grafo *g, int cidades) {
    g->total_cidades = cidades;
    for (int i = 1; i <= cidades; i++) {
        g->quantidade_adjacentes[i] = 0;
    }
}

// Adiciona uma aresta do vértice 'origem' para o vértice 'destino'
void adicionarAresta(Grafo *g, int origem, int destino) {
    g->adjacentes[origem][g->quantidade_adjacentes[origem]++] = destino;
}

// Primeira DFS: preenche a pilha com a ordem de finalização dos vértices
void dfs_finalizacao(Grafo *g, int cidade) {
    visitado[cidade] = 1;
    for (int i = 0; i < g->quantidade_adjacentes[cidade]; i++) {
        int vizinho = g->adjacentes[cidade][i];
        if (!visitado[vizinho]) {
            dfs_finalizacao(g, vizinho);
        }
    }
    // Adiciona à pilha ao terminar de visitar todos os vizinhos
    pilha_finalizacao[topo_pilha++] = cidade;
}

// Segunda DFS: marca todos os vértices de uma componente fortemente conexa
void dfs_componente(Grafo *g, int cidade) {
    visitado[cidade] = 1;
    for (int i = 0; i < g->quantidade_adjacentes[cidade]; i++) {
        int vizinho = g->adjacentes[cidade][i];
        if (!visitado[vizinho]) {
            dfs_componente(g, vizinho);
        }
    }
}

// Função principal do algoritmo de Kosaraju
// Retorna 1 se o grafo é fortemente conexo, 0 caso contrário
int eh_fortemente_conexo(int n) {
    memset(visitado, 0, sizeof(visitado));
    topo_pilha = 0;

    // Primeira DFS no grafo original para obter ordem de finalização
    for (int i = 1; i <= n; i++) {
        if (!visitado[i]) {
            dfs_finalizacao(&grafo_original, i);
        }
    }

    // Segunda DFS no grafo transposto, seguindo a ordem reversa da pilha
    memset(visitado, 0, sizeof(visitado));
    int componentes_fortemente_conexas = 0;
    for (int i = topo_pilha - 1; i >= 0; i--) {
        int cidade = pilha_finalizacao[i];
        if (!visitado[cidade]) {
            dfs_componente(&grafo_transposto, cidade);
            componentes_fortemente_conexas++;
        }
    }

    // Se só existe uma componente, o grafo é fortemente conexo
    return (componentes_fortemente_conexas == 1);
}

int main() {
    int n;
    // Lê o número de cidades
    scanf("%d", &n);
    inicializarGrafo(&grafo_original, n);
    inicializarGrafo(&grafo_transposto, n);

    // Lê as rodovias e monta os dois grafos
    for (int i = 0; i < n; i++) {
        int origem, destino;
        scanf("%d %d", &origem, &destino);
        adicionarAresta(&grafo_original, origem, destino);
        adicionarAresta(&grafo_transposto, destino, origem);
    }

    // Verifica e imprime se o grafo é fortemente conexo
    if (eh_fortemente_conexo(n)) {
        printf("S\n");
    } else {
        printf("N\n");
    }
    return 0;
}

/* 
Entrada: 
3
1 2
2 3
3 1

Saída: 
S

Entrada:
3
1 2
2 3
1 3

Saída: 
N

Entrada: 
6
1 2
2 3
4 1
5 6
3 5
6 4

Saída: 
S

Entrada:
6
1 2
2 3
3 1
4 5
5 6
6 4

Saída: 
N
*/