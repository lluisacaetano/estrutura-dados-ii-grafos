/*
    gcc -o questao1 "Questão1.c"
    ./questao1

    Problema: Dado um conjunto de roteadores e cabos com custos, encontrar o custo mínimo para conectar todos os roteadores.
    Solução: Algoritmo de Kruskal para encontrar a Árvore Geradora Mínima (MST).
        - Utiliza Union-Find para detectar ciclos e unir componentes.
        - Ordena as arestas por custo e seleciona as menores que não formam ciclo.
        - O resultado é o menor custo para conectar todos os roteadores.
*/

#include <stdio.h>
#include <stdlib.h>

// Estrutura para representar uma aresta (um cabo entre dois roteadores)
typedef struct {
    int origem;
    int destino;
    int custo;
} Aresta;

// Estrutura Union-Find
typedef struct {
    int *pai;
    int *nivel;
    int tamanho;
} UnionFind;

// Inicializa a estrutura Union-Find
UnionFind* inicializarUnionFind(int n) {
    UnionFind *unionFind = (UnionFind*)malloc(sizeof(UnionFind));
    unionFind->tamanho = n;
    unionFind->pai = (int*)malloc((n + 1) * sizeof(int));
    unionFind->nivel = (int*)malloc((n + 1) * sizeof(int));
    
    // Cada elemento começa como seu próprio pai 
    for (int i = 0; i <= n; i++) {
        unionFind->pai[i] = i;
        unionFind->nivel[i] = 0;
    }
    
    return unionFind;
}

// Encontra o representante do conjunto de x 
int encontrar(UnionFind *unionFind, int x) {
    if (unionFind->pai[x] != x) {
        unionFind->pai[x] = encontrar(unionFind, unionFind->pai[x]);
    }
    return unionFind->pai[x];
}

// Une dois conjuntos, se forem diferentes 
int unirConjuntos(UnionFind *unionFind, int x, int y) {
    int raizX = encontrar(unionFind, x);
    int raizY = encontrar(unionFind, y);
    
    if (raizX == raizY) {
        return 0; 
    }
    
    // Junta o conjunto de menor nível ao de maior nível
    if (unionFind->nivel[raizX] < unionFind->nivel[raizY]) {
        unionFind->pai[raizX] = raizY;
    } else if (unionFind->nivel[raizX] > unionFind->nivel[raizY]) {
        unionFind->pai[raizY] = raizX;
    } else {
        unionFind->pai[raizY] = raizX;
        unionFind->nivel[raizX]++;
    }
    
    return 1;
}

// Libera a memória alocada para Union-Find
void liberarUnionFind(UnionFind *unionFind) {
    free(unionFind->pai);
    free(unionFind->nivel);
    free(unionFind);
}

// Função de comparação para qsort (ordena as arestas por custo crescente)
int compararArestas(const void *a, const void *b) {
    Aresta *arestaA = (Aresta*)a;
    Aresta *arestaB = (Aresta*)b;
    return arestaA->custo - arestaB->custo;
}

int main() {
    int roteadores, cabos;
    scanf("%d %d", &roteadores, &cabos);
    
    // Aloca array para armazenar todas os cabos
    Aresta *arestas = (Aresta*)malloc(cabos * sizeof(Aresta));
    
    for (int i = 0; i < cabos; i++) {
        scanf("%d %d %d", &arestas[i].origem, &arestas[i].destino, &arestas[i].custo);
    }
    
    // Ordena as arestas por custo crescente
    qsort(arestas, cabos, sizeof(Aresta), compararArestas);
    UnionFind *unionFind = inicializarUnionFind(roteadores);
    
    int custoTotal = 0;      // Soma do custo da MST
    int arestasUsadas = 0;   // Quantidade de arestas já usadas na MST
    
    // Percorre as arestas em ordem de custo
    for (int i = 0; i < cabos && arestasUsadas < roteadores - 1; i++) {
        // Se a aresta conecta componentes diferentes, adiciona à MST
        if (unirConjuntos(unionFind, arestas[i].origem, arestas[i].destino)) {
            custoTotal += arestas[i].custo;
            arestasUsadas++;
        }
    }
    
    printf("%d\n", custoTotal);
    free(arestas);
    liberarUnionFind(unionFind);
    return 0;
}

/*
Entrada:
7 12
1 3 6
1 4 9
2 3 17
2 5 32
2 7 27
3 4 11
3 5 4
4 5 3
4 6 19
5 6 13
5 7 15
6 7 5

Saída:
48
*/