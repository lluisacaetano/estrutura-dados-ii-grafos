/*
    gcc -o questao8 "Questao8.c"
    ./questao8
    
    Solução otimizada usando Dijkstra com Priority Queue (Heap)
    
    Complexidade: O((C+V) log C) em vez de O(C³)
    
    Ideia: Usar duas distâncias para cada cidade:
    - dist[i][0]: menor custo para chegar na cidade i com número PAR de pedágios
    - dist[i][1]: menor custo para chegar na cidade i com número ÍMPAR de pedágios
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXC 10005
#define MAXV 100005
#define INF 1000000000

// Estrutura para representar uma aresta
typedef struct {
    int destino, custo, proximo;
} Aresta;

// Estrutura para o heap (priority queue)
typedef struct {
    int cidade, paridade, custo;
} No;

// Variáveis globais
Aresta arestas[MAXV];
int primeiro[MAXC];
int numArestas = 0;
int dist[MAXC][2];  // [cidade][paridade] - 0=par, 1=ímpar

// Heap para Dijkstra
No heap[MAXC * 2];
int heapSize = 0;

// Funções do heap
void trocar(int i, int j) {
    No temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}

void heapifyUp(int idx) {
    while (idx > 0) {
        int pai = (idx - 1) / 2;
        if (heap[pai].custo <= heap[idx].custo) break;
        trocar(pai, idx);
        idx = pai;
    }
}

void heapifyDown(int idx) {
    while (1) {
        int menor = idx;
        int esq = 2 * idx + 1;
        int dir = 2 * idx + 2;
        
        if (esq < heapSize && heap[esq].custo < heap[menor].custo) {
            menor = esq;
        }
        if (dir < heapSize && heap[dir].custo < heap[menor].custo) {
            menor = dir;
        }
        
        if (menor == idx) break;
        trocar(idx, menor);
        idx = menor;
    }
}

void inserirHeap(int cidade, int paridade, int custo) {
    heap[heapSize].cidade = cidade;
    heap[heapSize].paridade = paridade;
    heap[heapSize].custo = custo;
    heapifyUp(heapSize);
    heapSize++;
}

No extrairMin() {
    No min = heap[0];
    heapSize--;
    if (heapSize > 0) {
        heap[0] = heap[heapSize];
        heapifyDown(0);
    }
    return min;
}

int heapVazio() {
    return heapSize == 0;
}

// Adiciona aresta bidirecional
void adicionaAresta(int u, int v, int custo) {
    // u -> v
    arestas[numArestas].destino = v;
    arestas[numArestas].custo = custo;
    arestas[numArestas].proximo = primeiro[u];
    primeiro[u] = numArestas++;
    
    // v -> u  
    arestas[numArestas].destino = u;
    arestas[numArestas].custo = custo;
    arestas[numArestas].proximo = primeiro[v];
    primeiro[v] = numArestas++;
}

int dijkstra(int origem, int destino, int c) {
    // Inicializa distâncias
    for (int i = 1; i <= c; i++) {
        dist[i][0] = dist[i][1] = INF;
    }
    
    // Distância inicial: origem com 0 pedágios (par)
    dist[origem][0] = 0;
    inserirHeap(origem, 0, 0);
    
    while (!heapVazio()) {
        No atual = extrairMin();
        int u = atual.cidade;
        int paridade = atual.paridade;
        int custoAtual = atual.custo;
        
        // Se já encontramos um caminho melhor, ignora
        if (custoAtual > dist[u][paridade]) continue;
        
        // Se chegou no destino com paridade par
        if (u == destino && paridade == 0) {
            return custoAtual;
        }
        
        // Explora vizinhos
        for (int idx = primeiro[u]; idx != -1; idx = arestas[idx].proximo) {
            int v = arestas[idx].destino;
            int custoAresta = arestas[idx].custo;
            int novaParidade = 1 - paridade;  // Inverte paridade
            int novoCusto = custoAtual + custoAresta;
            
            // Se encontrou um caminho melhor
            if (novoCusto < dist[v][novaParidade]) {
                dist[v][novaParidade] = novoCusto;
                inserirHeap(v, novaParidade, novoCusto);
            }
        }
    }
    
    return -1;  // Não é possível chegar com número par de pedágios
}

int main() {
    int c, v;
    scanf("%d %d", &c, &v);
    
    // Inicializa lista de adjacência
    for (int i = 1; i <= c; i++) {
        primeiro[i] = -1;
    }
    numArestas = 0;
    heapSize = 0;
    
    // Lê arestas
    for (int i = 0; i < v; i++) {
        int c1, c2, g;
        scanf("%d %d %d", &c1, &c2, &g);
        adicionaAresta(c1, c2, g);
    }
    
    int resultado = dijkstra(1, c, c);
    printf("%d\n", resultado);
    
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