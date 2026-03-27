/*
    gcc -o questao9 "Questao9.c"
    ./questao9

    Problema: 1391 - Quase Menor Caminho
    Encontrar o menor caminho entre dois pontos tal que nenhuma aresta do caminho
    pertença a algum caminho mínimo entre origem e destino.

    Solução:
    1. Calcular distância mínima da origem para todos os pontos (Dijkstra)
    2. Calcular distância mínima de todos os pontos para o destino (Dijkstra reverso)
    3. Marcar todas as arestas que pertencem a algum caminho mínimo
    4. Executar Dijkstra novamente ignorando as arestas marcadas
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAXN 505
#define MAXM 10005
#define INF 1000000000

typedef struct Aresta {
    int destino, peso;
    struct Aresta *prox;
} Aresta;

Aresta *grafo[MAXN];      // Grafo original
Aresta *grafo_rev[MAXN];  // Grafo reverso
int dist_origem[MAXN];    // Distância da origem
int dist_destino[MAXN];   // Distância para o destino
int visitado[MAXN];
int bloqueada[MAXN][MAXN]; // Matriz para marcar arestas bloqueadas

void adicionaAresta(int u, int v, int p) {
    // Adiciona no grafo normal
    Aresta *nova = (Aresta*)malloc(sizeof(Aresta));
    nova->destino = v;
    nova->peso = p;
    nova->prox = grafo[u];
    grafo[u] = nova;
    
    // Adiciona no grafo reverso
    nova = (Aresta*)malloc(sizeof(Aresta));
    nova->destino = u;
    nova->peso = p;
    nova->prox = grafo_rev[v];
    grafo_rev[v] = nova;
}

void dijkstra(int origem, int dist[], Aresta *g[], int n) {
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visitado[i] = 0;
    }
    
    dist[origem] = 0;
    
    for (int count = 0; count < n; count++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!visitado[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }
        
        if (u == -1 || dist[u] == INF) break;
        
        visitado[u] = 1;
        
        for (Aresta *a = g[u]; a; a = a->prox) {
            int v = a->destino;
            if (dist[u] + a->peso < dist[v]) {
                dist[v] = dist[u] + a->peso;
            }
        }
    }
}

int dijkstraSemBloqueadas(int origem, int destino, int n) {
    int dist[MAXN];
    
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visitado[i] = 0;
    }
    
    dist[origem] = 0;
    
    for (int count = 0; count < n; count++) {
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (!visitado[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }
        
        if (u == -1 || dist[u] == INF) break;
        
        visitado[u] = 1;
        
        for (Aresta *a = grafo[u]; a; a = a->prox) {
            int v = a->destino;
            // Ignora arestas bloqueadas
            if (!bloqueada[u][v] && dist[u] + a->peso < dist[v]) {
                dist[v] = dist[u] + a->peso;
            }
        }
    }
    
    return dist[destino] == INF ? -1 : dist[destino];
}

void limpaGrafo(int n) {
    for (int i = 0; i < n; i++) {
        Aresta *a = grafo[i];
        while (a) {
            Aresta *tmp = a;
            a = a->prox;
            free(tmp);
        }
        grafo[i] = NULL;
        
        a = grafo_rev[i];
        while (a) {
            Aresta *tmp = a;
            a = a->prox;
            free(tmp);
        }
        grafo_rev[i] = NULL;
    }
}

int main() {
    int n, m, s, d;
    
    while (1) {
        scanf("%d %d", &n, &m);
        if (n == 0 && m == 0) break;
        
        scanf("%d %d", &s, &d);
        
        limpaGrafo(n);
        
        // Inicializa matriz de arestas bloqueadas
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                bloqueada[i][j] = 0;
            }
        }
        
        // Lê as arestas
        for (int i = 0; i < m; i++) {
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);
            adicionaAresta(u, v, p);
        }
        
        // 1. Calcular distâncias da origem
        dijkstra(s, dist_origem, grafo, n);
        
        // 2. Calcular distâncias para o destino (grafo reverso)
        dijkstra(d, dist_destino, grafo_rev, n);
        
        // Se não há caminho, retorna -1
        if (dist_origem[d] == INF) {
            printf("-1\n");
            continue;
        }
        
        int dist_minima = dist_origem[d];
        
        // 3. Marcar arestas que pertencem a caminhos mínimos
        for (int u = 0; u < n; u++) {
            for (Aresta *a = grafo[u]; a; a = a->prox) {
                int v = a->destino;
                // Se dist_origem[u] + peso + dist_destino[v] = dist_minima,
                // então a aresta (u,v) pertence a um caminho mínimo
                if (dist_origem[u] != INF && dist_destino[v] != INF &&
                    dist_origem[u] + a->peso + dist_destino[v] == dist_minima) {
                    bloqueada[u][v] = 1;
                }
            }
        }
        
        // 4. Encontrar o menor caminho sem usar arestas bloqueadas
        int resultado = dijkstraSemBloqueadas(s, d, n);
        printf("%d\n", resultado);
    }
    
    return 0;
}

/*
Entrada: 
4 5 4
1 2 9
1 3 0
2 3 8
2 4 7
3 4 4
1 4

Saída: 
7

Entrada:
2 1

Saída: 
9

Entrada:
3 1

Saída:
8

Entrada:
4 3

Saída:
7

Entrada:
4 5 2
1 2 30
2 3 20
3 4 10
4 1 40
2 4 50
1 3

Saída:
20

Entrada:
1 2

Saída:
40

0 0 Finaliza a entrada
*/