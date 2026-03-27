/*
    gcc -o questao5 "Questão5.c"
    ./questao5

    Problema:
    Dado um grafo direcionado com pesos, encontrar o "quase menor caminho" entre dois pontos S e D.
    O quase menor caminho é o menor caminho possível que não utiliza NENHUMA aresta que pertença a algum caminho mínimo entre S e D.

    Solução:
        1. Usa Dijkstra para encontrar as distâncias mínimas de S para todos os vértices.
        2. Usa Dijkstra reverso para encontrar as distâncias mínimas de todos os vértices para D.
        3. Identifica quais arestas fazem parte de algum caminho mínimo:
            - Uma aresta (u,v) com peso w faz parte de um caminho mínimo se:
                dist[S][u] + w + dist[v][D] == dist[S][D]
        4. Remove todas essas arestas do grafo.
        5. Executa Dijkstra novamente no grafo modificado para encontrar o quase menor caminho.
*/

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define INF 0x3f3f3f3fU   // Valor que representa "infinito" para distâncias
#define MAXSIZE 1200      // Tamanho máximo do grafo

typedef unsigned uint;   

uint distancia[MAXSIZE];                   // Vetor de distâncias mínimas
uint matrizAdj[MAXSIZE][MAXSIZE];          // Matriz de adjacência do grafo

// Função de Dijkstra para encontrar o menor caminho de origem até todos os outros vértices
void dijkstra(int origem, int numVertices, uint grafo[MAXSIZE][MAXSIZE], uint *dist);

int main(void) {
    int numVertices, numArestas, verticeA, verticeB;
    int origem, destino, proibido;

    // Enquanto houver entrada de numVertices e numArestas 
    while (scanf("%d %d", &numVertices, &numArestas) == 2)
    {
        // Inicializa a matriz do grafo com INF
        for (int i = 0; i <= numVertices; ++i)
            for (int j = 0; j <= numVertices; ++j)
                matrizAdj[i][j] = INF;

        // Lê as arestas e marca na matriz (grafo não direcionado, peso 1)
        for (int i = 0; i < numArestas; ++i)
        {
            scanf("%d %d", &verticeA, &verticeB);
            matrizAdj[verticeA][verticeB] = matrizAdj[verticeB][verticeA] = 1;
        }

        // Lê origem, destino e vértice proibido
        scanf("%d %d %d", &origem, &destino, &proibido);

        // Remove todas as conexões do vértice proibido
        for (int i = 0; i <= numVertices; ++i)
            matrizAdj[proibido][i] = matrizAdj[i][proibido] = INF;

        // Executa Dijkstra a partir do vértice origem
        dijkstra(origem, numVertices, matrizAdj, distancia);

        // Se não existe caminho, imprime -1. Caso contrário, imprime a distância mínima.
        if (distancia[destino] == INF)
            puts("-1");
        else
            printf("%u\n", distancia[destino]);
    }

    return 0;
}

// Implementação do algoritmo de Dijkstra (versão simples, O(n^2))
void dijkstra(int origem, int numVertices, uint grafo[MAXSIZE][MAXSIZE], uint *dist){
    bool visitado[MAXSIZE];                 // Vetor de visitados
    memset(visitado, 0, sizeof(visitado));  // Inicializa todos como não visitados

    // Inicializa todas as distâncias como infinito
    for (int i = 0; i <= numVertices; ++i)
        dist[i] = INF;

    dist[origem] = 0; // Distância da origem para ela mesma é 0

    // Para cada vértice do grafo
    for (int i = 0; i <= numVertices; ++i)
    {
        int menorVertice = -1;
        // Encontra o vértice não visitado com menor distância
        for (int j = 0; j <= numVertices; ++j)
            if (!visitado[j] && (menorVertice == -1 || dist[j] < dist[menorVertice]))
                menorVertice = j;

        // Se não encontrou vértice ou todos os restantes são inacessíveis, termina
        if (menorVertice == -1 || dist[menorVertice] == INF)
            break;

        visitado[menorVertice] = true; // Marca como visitado

        // Relaxa as arestas do vértice menorVertice
        for (int j = 0; j <= numVertices; ++j)
            if (dist[menorVertice] + grafo[menorVertice][j] < dist[j])
                dist[j] = dist[menorVertice] + grafo[menorVertice][j];
    }
}

/*
Entrada:
7 9
0 6
0 1 1
0 2 1
0 3 2
0 4 3
1 5 2
2 6 4
3 6 2
4 6 4
5 6 1

Saída: 
5

4 6
0 2
0 1 1
1 2 1
1 3 1
3 2 1
2 0 3
3 0 2

Saída: 
-1 

6 8
0 1
0 1 1
0 2 2
0 3 3
2 5 3
3 4 2
4 1 1
5 1 1
3 0 1

Saída:
6

0 0 Finaliza a entrada
*/