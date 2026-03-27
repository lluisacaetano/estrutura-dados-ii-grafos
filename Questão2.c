/*
    gcc -o questao2 "Questão2.c"
    ./questao2
    
    Este programa verifica se um circuito digital é válido, modelando o circuito como um grafo direcionado.
    - Usa dois grafos: um direto (para verificar caminhos das entradas para as saídas) e um reverso (para verificar caminhos das saídas para as entradas).
    - Utiliza busca em profundidade (DFS) para detecção de ciclos e verificação de alcançabilidade.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NOS 30005
#define MAX_ARESTAS 100

typedef struct {
    int listaAdj[MAX_NOS][MAX_ARESTAS];  // Lista de adjacência
    int qtd_adj[MAX_NOS];                // Número de vizinhos de cada nó
    int total_nos;                       // Total de nós no grafo
} Grafo;

Grafo grafo_direto, grafo_reverso;
int entradas, internos, saidas;  
int visitado[MAX_NOS];
int em_pilha[MAX_NOS];

// Inicializa o grafo com o número de nós
void inicializarGrafo(Grafo *g, int nos) {
    g->total_nos = nos;
    for (int i = 0; i <= nos; i++) {
        g->qtd_adj[i] = 0;
    }
}

// Adiciona uma aresta do nó 'origem' para o nó 'destino'
void adicionarAresta(Grafo *g, int origem, int destino) {
    g->listaAdj[origem][g->qtd_adj[origem]++] = destino;
}

// Busca em profundidade para detectar ciclos
int buscarCicloDFS(Grafo *g, int no) {
    visitado[no] = 1;
    em_pilha[no] = 1;

    for (int i = 0; i < g->qtd_adj[no]; i++) {
        int vizinho = g->listaAdj[no][i];

        if (em_pilha[vizinho]) {
            // Encontrou ciclo
            return 1;
        }

        if (!visitado[vizinho] && buscarCicloDFS(g, vizinho)) {
            return 1;
        }
    }

    em_pilha[no] = 0;
    return 0;
}

// Verifica se o grafo possui ciclos
int existeCiclo(Grafo *g) {
    memset(visitado, 0, sizeof(visitado));
    memset(em_pilha, 0, sizeof(em_pilha));

    for (int i = 1; i <= g->total_nos; i++) {
        if (!visitado[i] && buscarCicloDFS(g, i)) {
            return 1;
        }
    }
    return 0;
}

// Busca em profundidade para verificar se um nó alcança alguma saída
int alcancaSaidaDFS(Grafo *g, int no) {
    visitado[no] = 1;

    if (no >= entradas + internos + 1 && no <= entradas + internos + saidas) {
        return 1;
    }

    for (int i = 0; i < g->qtd_adj[no]; i++) {
        int vizinho = g->listaAdj[no][i];
        if (!visitado[vizinho] && alcancaSaidaDFS(g, vizinho)) {
            return 1;
        }
    }

    return 0;
}

// Verifica se um nó pode alcançar alguma saída principal
int VerificaNoAlcancaSaida(Grafo *g, int no) {
    memset(visitado, 0, sizeof(visitado));
    return alcancaSaidaDFS(g, no);
}

// Busca em profundidade para verificar se um nó pode ser alcançado por alguma entrada
int alcancadoPorEntradaDFS(Grafo *g, int no) {
    visitado[no] = 1;

    if (no >= 1 && no <= entradas) {
        return 1;
    }

    for (int i = 0; i < g->qtd_adj[no]; i++) {
        int vizinho = g->listaAdj[no][i];
        if (!visitado[vizinho] && alcancadoPorEntradaDFS(g, vizinho)) {
            return 1;
        }
    }

    return 0;
}

// Verifica se um nó pode ser alcançado por alguma entrada
int noPodeSerAlcancadoPorEntrada(Grafo *g, int no) {
    memset(visitado, 0, sizeof(visitado));
    return alcancadoPorEntradaDFS(g, no);
}

int main() {
    scanf("%d %d %d", &entradas, &internos, &saidas);

    int total_nos = entradas + internos + saidas;
    inicializarGrafo(&grafo_direto, total_nos);
    inicializarGrafo(&grafo_reverso, total_nos);

    for (int circuito = 1; circuito <= internos; circuito++) {
        int K;
        scanf("%d", &K);

        int id_circuito = entradas + circuito;

        for (int j = 0; j < K; j++) {
            int fonte_entrada;
            scanf("%d", &fonte_entrada);

            // Adiciona aresta no grafo direto (entrada -> circuito interno)
            adicionarAresta(&grafo_direto, fonte_entrada, id_circuito);
            // Adiciona aresta no grafo reverso (circuito interno -> entrada)
            adicionarAresta(&grafo_reverso, id_circuito, fonte_entrada);
        }
    }

    for (int saida = 1; saida <= saidas; saida++) {
        int fonte_saida;
        scanf("%d", &fonte_saida);

        int id_saida = entradas + internos + saida;

        // Adiciona aresta no grafo direto (fonte -> saída)
        adicionarAresta(&grafo_direto, fonte_saida, id_saida);
        // Adiciona aresta no grafo reverso (saída -> fonte)
        adicionarAresta(&grafo_reverso, id_saida, fonte_saida);
    }

    // 1. Verifica se há ciclos no circuito
    if (existeCiclo(&grafo_direto)) {
        printf("u.u\n"); // Circuito inválido: possui ciclo
        return 0;
    }

    // 2. Verifica se todas as entradas podem alcançar alguma saída principal
    for (int i = 1; i <= entradas; i++) {
        if (!VerificaNoAlcancaSaida(&grafo_direto, i)) {
            printf("u.u\n"); // Circuito inválido: entrada isolada
            return 0;
        }
    }

    // 3. Verifica se todas as saídas dos circuitos internos podem alcançar alguma saída principal
    for (int i = 1; i <= internos; i++) {
        int id_circuito = entradas + i;
        if (!VerificaNoAlcancaSaida(&grafo_direto, id_circuito)) {
            printf("u.u\n"); // Circuito inválido: circuito interno isolado
            return 0;
        }
    }

    // 4. Verifica se todas as saídas principais podem ser alcançadas por alguma entrada
    for (int i = 1; i <= saidas; i++) {
        int id_saida = entradas + internos + i;
        if (!noPodeSerAlcancadoPorEntrada(&grafo_reverso, id_saida)) {
            printf("u.u\n"); // Circuito inválido: saída inalcançável
            return 0;
        }
    }

    // Se passou por todas as verificações, o circuito é válido
    printf("o.o\n");
    return 0;
}

/*
Entrada: 
3 3 3
3 1 2 3
3 1 2 6
2 3 4
1 5 6

Saída: 
o.o

Entrada: 
3 3 2
3 1 2 3
1 6
1 5
4 6

Saída: 
u.u

Entrada:
3 3 2
3 1 2 3
3 1 2 6
2 3 4
1 6

Saída: 
u.u
*/