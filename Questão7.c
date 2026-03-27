/*
    gcc -o questao7 "Questão7.c"
    ./questao7

    Problema:
    Dada uma rede de antenas com coordenadas e raios de alcance, calcule o menor caminho 
    (menor soma de distâncias truncadas) entre pares de antenas, considerando apenas conexões possíveis (dentro do raio).

    Solução:
    O programa constrói um grafo dirigido onde há aresta de i para j se j está no alcance de i, com peso igual à 
    distância truncada. Para cada consulta, utiliza o algoritmo de Dijkstra para encontrar o menor caminho entre as 
    antenas solicitadas.
*/

#include <stdio.h>
#include <math.h>
#include <limits.h>

#define MAXANTENAS 100
#define INFINITO INT_MAX

typedef struct {
    int x, y, raio;
} Antena;

Antena antenas[MAXANTENAS];
int numantenas;
double grafo[MAXANTENAS][MAXANTENAS];
int visitado[MAXANTENAS];
double distancia[MAXANTENAS];

double calcularDistancia(int i, int j) {
    int dx = antenas[i].x - antenas[j].x;
    int dy = antenas[i].y - antenas[j].y;
    return sqrt(dx * dx + dy * dy);
}

int verificarConexao(int i, int j) {
    double dist = calcularDistancia(i, j);
    return dist <= antenas[i].raio;
}

void construirGrafo() {
    int i, j;
    
    for (i = 0; i < numantenas; i++) {
        for (j = 0; j < numantenas; j++) {
            if (i == j) {
                grafo[i][j] = 0;
            } else if (verificarConexao(i, j)) {
                grafo[i][j] = calcularDistancia(i, j);
            } else {
                grafo[i][j] = INFINITO;
            }
        }
    }
}

int encontrarMenorDistancia() {
    int minimo = INFINITO;
    int indiceminimo = -1;
    int i;
    
    for (i = 0; i < numantenas; i++) {
        if (!visitado[i] && distancia[i] < minimo) {
            minimo = distancia[i];
            indiceminimo = i;
        }
    }
    
    return indiceminimo;
}

int dijkstra(int origem, int destino) {
    int i, j;
    
    // Inicializar arrays
    for (i = 0; i < numantenas; i++) {
        distancia[i] = INFINITO;
        visitado[i] = 0;
    }
    
    distancia[origem] = 0;
    
    for (i = 0; i < numantenas - 1; i++) {
        int u = encontrarMenorDistancia();
        
        if (u == -1) break;
        
        visitado[u] = 1;
        
        for (j = 0; j < numantenas; j++) {
            if (!visitado[j] && grafo[u][j] != INFINITO && 
                distancia[u] != INFINITO && 
                distancia[u] + grafo[u][j] < distancia[j]) {
                distancia[j] = distancia[u] + grafo[u][j];
            }
        }
    }
    
    if (distancia[destino] == INFINITO) {
        return -1;
    } else {
        return (int)distancia[destino];
    }
}

int main() {
    int i, numcalculos;
    
    while (scanf("%d", &numantenas) == 1 && numantenas != 0) {
        // Ler dados das antenas
        for (i = 0; i < numantenas; i++) {
            scanf("%d %d %d", &antenas[i].x, &antenas[i].y, &antenas[i].raio);
        }
        
        // Construir grafo de conexões
        construirGrafo();
        
        // Ler número de cálculos
        scanf("%d", &numcalculos);
        
        // Processar cada cálculo
        for (i = 0; i < numcalculos; i++) {
            int antena1, antena2;
            scanf("%d %d", &antena1, &antena2);
            
            // Converter para índices base 0
            antena1--;
            antena2--;
            
            int resultado = dijkstra(antena1, antena2);
            printf("%d\n", resultado);
        }
    }
    
    return 0;
}

/*
Entrada:
2
0 3 3
2 1 1
2
1 2
2 1
3
1 1 2
0 0 1
1 2 2
4
1 3
2 3
3 1
3 3
0

Saída:

*/