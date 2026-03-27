/*
    gcc -o questao10 "Questão10.c"
    ./questao10
    
    PROBLEMA:
    A SBC precisa transportar balões entre depósitos e sedes regionais em um
    arquipélago ligado por pontes. Cada ponte tem um limite máximo de peso.
    O objetivo é encontrar o maior peso que pode ser transportado entre
    dois pontos específicos.

    SOLUÇÃO: Utiliza algoritmo de Kruskal modificado para construir uma Maximum
    Spanning Tree (MST). Depois usa LCA (Lowest Common Ancestor) para responder
    consultas em O(log N). O peso máximo entre dois vértices é o menor peso
    no caminho único da MST entre eles.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 20001
#define MAX_ARESTAS 100001
#define LOG_MAX 20

typedef struct {
    int u, v, peso;
} Aresta;

typedef struct {
    int destino, peso, proximo;
} AdjList;

// Union-Find
int pai[MAX_VERTICES];
int rank_uf[MAX_VERTICES];

// MST e LCA
AdjList adj[MAX_VERTICES * 2];
int cabeca[MAX_VERTICES];
int contador_adj;
int profundidade[MAX_VERTICES];
int ancestral[MAX_VERTICES][LOG_MAX];
int peso_minimo[MAX_VERTICES][LOG_MAX];

Aresta arestas[MAX_ARESTAS];

// Inicializa Union-Find
void inicializar_uf(int n) {
    for (int i = 1; i <= n; i++) {
        pai[i] = i;
        rank_uf[i] = 0;
    }
}

// Encontra o representante do conjunto
int encontrar(int x) {
    if (pai[x] != x) {
        pai[x] = encontrar(pai[x]);
    }
    return pai[x];
}

// Une dois conjuntos
int unir(int x, int y) {
    int px = encontrar(x);
    int py = encontrar(y);
    
    if (px == py) return 0;
    
    if (rank_uf[px] < rank_uf[py]) {
        pai[px] = py;
    } else if (rank_uf[px] > rank_uf[py]) {
        pai[py] = px;
    } else {
        pai[py] = px;
        rank_uf[px]++;
    }
    return 1;
}

// Adiciona aresta à lista de adjacência
void adicionar_adj(int u, int v, int peso) {
    adj[contador_adj].destino = v;
    adj[contador_adj].peso = peso;
    adj[contador_adj].proximo = cabeca[u];
    cabeca[u] = contador_adj++;
}

// Compara arestas por peso (ordem decrescente)
int comparar_arestas(const void* a, const void* b) {
    Aresta* ea = (Aresta*)a;
    Aresta* eb = (Aresta*)b;
    return eb->peso - ea->peso;
}

// Constrói a Maximum Spanning Tree
void construir_mst(int n, int m) {
    qsort(arestas, m, sizeof(Aresta), comparar_arestas);
    
    inicializar_uf(n);
    contador_adj = 0;
    for (int i = 1; i <= n; i++) {
        cabeca[i] = -1;
    }
    
    for (int i = 0; i < m; i++) {
        if (unir(arestas[i].u, arestas[i].v)) {
            adicionar_adj(arestas[i].u, arestas[i].v, arestas[i].peso);
            adicionar_adj(arestas[i].v, arestas[i].u, arestas[i].peso);
        }
    }
}

// DFS para preprocessar LCA
void dfs(int v, int pai_v, int prof, int peso_pai) {
    profundidade[v] = prof;
    ancestral[v][0] = pai_v;
    peso_minimo[v][0] = peso_pai;
    
    // Preprocessa ancestrais
    for (int i = 1; i < LOG_MAX; i++) {
        if (ancestral[v][i-1] != -1) {
            ancestral[v][i] = ancestral[ancestral[v][i-1]][i-1];
            if (ancestral[v][i] != -1) {
                int peso1 = peso_minimo[v][i-1];
                int peso2 = peso_minimo[ancestral[v][i-1]][i-1];
                peso_minimo[v][i] = (peso1 < peso2) ? peso1 : peso2;
            }
        }
    }
    
    // Visita filhos
    for (int i = cabeca[v]; i != -1; i = adj[i].proximo) {
        int u = adj[i].destino;
        if (u != pai_v) {
            dfs(u, v, prof + 1, adj[i].peso);
        }
    }
}

// Preprocessa LCA para todas as consultas
void preprocessar_lca(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < LOG_MAX; j++) {
            ancestral[i][j] = -1;
            peso_minimo[i][j] = 0;
        }
        profundidade[i] = -1;
    }
    
    // Executa DFS a partir de qualquer vértice não visitado
    for (int i = 1; i <= n; i++) {
        if (profundidade[i] == -1) {
            dfs(i, -1, 0, 0);
        }
    }
}

// Encontra o peso mínimo no caminho entre u e v
int consultar_peso_minimo(int u, int v) {
    if (profundidade[u] < profundidade[v]) {
        int temp = u;
        u = v;
        v = temp;
    }
    
    int peso_min = 1000000;
    int diff = profundidade[u] - profundidade[v];
    
    // Sobe u até o mesmo nível de v
    for (int i = 0; i < LOG_MAX; i++) {
        if ((diff >> i) & 1) {
            if (peso_minimo[u][i] < peso_min) {
                peso_min = peso_minimo[u][i];
            }
            u = ancestral[u][i];
        }
    }
    
    if (u == v) return peso_min;
    
    // Sobe ambos até encontrar LCA
    for (int i = LOG_MAX - 1; i >= 0; i--) {
        if (ancestral[u][i] != ancestral[v][i]) {
            if (peso_minimo[u][i] < peso_min) {
                peso_min = peso_minimo[u][i];
            }
            if (peso_minimo[v][i] < peso_min) {
                peso_min = peso_minimo[v][i];
            }
            u = ancestral[u][i];
            v = ancestral[v][i];
        }
    }
    
    // Último passo até LCA
    if (peso_minimo[u][0] < peso_min) {
        peso_min = peso_minimo[u][0];
    }
    if (peso_minimo[v][0] < peso_min) {
        peso_min = peso_minimo[v][0];
    }
    
    return peso_min;
}

int main() {
    int n, m, s;
    
    while (scanf("%d %d %d", &n, &m, &s) == 3) {
        // Lê arestas
        for (int i = 0; i < m; i++) {
            scanf("%d %d %d", &arestas[i].u, &arestas[i].v, &arestas[i].peso);
        }
        
        // Constrói MST e preprocessa LCA
        construir_mst(n, m);
        preprocessar_lca(n);
        
        // Responde consultas
        for (int i = 0; i < s; i++) {
            int sede, deposito;
            scanf("%d %d", &sede, &deposito);
            printf("%d\n", consultar_peso_minimo(deposito, sede));
        }
    }
    
    return 0;
}

/*
Entrada:
4 4
1 2 2
2 3 1
2 4 10
3 4 6

Saída:
12

Entrada: 
5 6
1 2 3
2 3 5
3 5 2
5 1 8
2 4 1
4 5 4

Saída:
-1
*/