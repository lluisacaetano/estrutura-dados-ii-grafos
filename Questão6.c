/*
    gcc -o questao6 "Questão6.c"
    ./questao6

    Problema:
    Dado N sedes que precisam ser conectadas por fibra ótica, onde algumas conexões já existem e outras precisam ser construídas ou removidas,
    calcule o menor custo para criar uma rede minimal (árvore geradora mínima), considerando os custos de construção e remoção.

    Solução:
    - Para cada par de sedes, se já existe cabo, o custo efetivo de mantê-lo na árvore é negativo (economia de remoção);
      se não existe, o custo efetivo é o custo de construção.
    - Calcula-se o custo inicial de remover todos os cabos existentes.
    - Aplica-se o algoritmo de Kruskal para encontrar a árvore geradora mínima (MST) com os custos efetivos.
    - O custo mínimo final é o custo inicial de remoção mais a soma dos custos efetivos das arestas da MST.
*/
#include <stdio.h>
#include <stdlib.h>

// Estrutura para representar uma aresta
typedef struct Aresta {
    int custoEfetivo;
    int u, v;
} Aresta;

// Estrutura para o Union-Find (DSU)
typedef struct DSU {
    int *pai;
    int numComponentes;
} DSU;

// Função de inicialização do DSU
void inicializarDSU(DSU *dsu, int n) {
    dsu->pai = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        dsu->pai[i] = i;
    }
    dsu->numComponentes = n;
}

// Função para encontrar o representante (raiz) de um conjunto
int encontrar(DSU *dsu, int i) {
    if (dsu->pai[i] == i) {
        return i;
    }
    return dsu->pai[i] = encontrar(dsu, dsu->pai[i]);
}

// Função para unir dois conjuntos
int unir(DSU *dsu, int i, int j) {
    int raizI = encontrar(dsu, i);
    int raizJ = encontrar(dsu, j);
    if (raizI != raizJ) {
        dsu->pai[raizJ] = raizI;
        dsu->numComponentes--;
        return 1; // Unidos com sucesso
    }
    return 0; // Já estavam no mesmo conjunto
}

// Função de comparação para qsort (ordena as arestas pelo custo efetivo)
int compararArestas(const void *a, const void *b) {
    return ((Aresta *)a)->custoEfetivo - ((Aresta *)b)->custoEfetivo;
}

int main() {
    int n;
    scanf("%d", &n);

    int **matriz = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        matriz[i] = (int *)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            scanf("%d", &matriz[i][j]);
        }
    }

    long long custoTotalInicialRemocao = 0;
    Aresta *arestas = (Aresta *)malloc((n * (n - 1) / 2) * sizeof(Aresta));
    int indiceArestas = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) { // Iteramos apenas sobre a parte superior da matriz para evitar duplicatas e a diagonal
            int custoOperacao = matriz[i][j];
            int existeCabo = matriz[j][i]; // Verifica se o cabo existe (valor na posição (j, i))

            if (existeCabo == 1) {
                // Cabo existe. Seu custo de remoção é custoOperacao.
                // Adicionamos esse valor ao custo inicial total de remoção.
                custoTotalInicialRemocao += custoOperacao;
                // Se mantivermos este cabo na AGM, "economizamos" o custo de remoção.
                // Então, seu custo efetivo para a AGM é negativo do custo de remoção.
                arestas[indiceArestas].custoEfetivo = -custoOperacao;
            } else {
                // Cabo não existe. Seu custo de construção é custoOperacao.
                // Seu custo efetivo para a AGM é o próprio custo de construção.
                arestas[indiceArestas].custoEfetivo = custoOperacao;
            }
            arestas[indiceArestas].u = i;
            arestas[indiceArestas].v = j;
            indiceArestas++;
        }
    }

    // Ordena as arestas pelo custo efetivo (do menor para o maior)
    qsort(arestas, indiceArestas, sizeof(Aresta), compararArestas);

    DSU dsu;
    inicializarDSU(&dsu, n);
    long long somaCustosEfetivosAGM = 0;
    int arestasNaAGMContagem = 0;

    // Percorre as arestas ordenadas para construir a AGM
    for (int i = 0; i < indiceArestas && arestasNaAGMContagem < n - 1; i++) {
        if (unir(&dsu, arestas[i].u, arestas[i].v)) {
            somaCustosEfetivosAGM += arestas[i].custoEfetivo;
            arestasNaAGMContagem++;
        }
    }

    // O custo final é o custo inicial de remover todos os cabos
    // mais a soma efetiva dos custos das arestas escolhidas na AGM.
    // As "economias" (custos negativos) na AGM compensam o custo inicial de remoção.
    // Os custos de construção (custos positivos) se somam.
    long long custoMinimoFinal = custoTotalInicialRemocao + somaCustosEfetivosAGM;

    printf("%lld\n", custoMinimoFinal);

    // Libera a memória alocada
    for (int i = 0; i < n; i++) {
        free(matriz[i]);
    }
    free(matriz);
    free(arestas);
    free(dsu.pai);

    return 0;
}

/*
Entrada: 
4
0 50 30 40
0 0 60 70
1 0 0 20
1 0 1 0

Saída: 
70

Entrada:
4
0 50 30 40
0 0 60 70
0 0 0 20
0 0 0 0

Saída: 
100

Entrada:
4
0 8 1 32
1 0 2 16
1 1 0 4
1 1 1 0

Saída: 
11
*/