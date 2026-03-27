/*
    gcc -o questao4 "Questão4.c"
    ./questao4    

    Problema: Determinar quantas famílias distintas existem numa população baseado em relações de parentesco entre pares de pessoas.

    Solução: 
    - Usar Union-Find para agrupar pessoas da mesma família.
    Inicialmente cada pessoa é uma família. Para cada relação, unimos as famílias. No final, contamos quantas famílias distintas restaram.
 */

#include <stdio.h>

int pai[50001];

// Função para inicializar o conjunto
void inicializar(int n) {
    for (int i = 1; i <= n; i++) {
        pai[i] = i;  // Cada elemento é pai de si mesmo inicialmente
    }
}

// Função para encontrar a raiz do conjunto
int encontrar(int x) {
    if (pai[x] != x) {
        pai[x] = encontrar(pai[x]);  
    }
    return pai[x];
}

// Função para unir dois conjuntos
void unir(int x, int y) {
    int raiz_x = encontrar(x);
    int raiz_y = encontrar(y);
    
    if (raiz_x != raiz_y) {
        pai[raiz_x] = raiz_y;  
    }
}

int main() {
    int n, m;
    int pessoa1, pessoa2;
    
    // Lê o número de pessoas e número de relações
    scanf("%d %d", &n, &m);
    
    // Inicializa o conjunto
    inicializar(n);
    
    // Lê as M relações de parentesco
    for (int i = 0; i < m; i++) {
        scanf("%d %d", &pessoa1, &pessoa2);
        unir(pessoa1, pessoa2);
    }
    
    // Conta quantas famílias distintas existem
    int num_familias = 0;
    for (int i = 1; i <= n; i++) {
        if (encontrar(i) == i) {  // Se é representante de uma família
            num_familias++;
        }
    }
    
    printf("%d\n", num_familias);
    
    return 0;
}

/*
Entrada:
4 4
1 2
2 3
3 4
4 1

Saída:
1

Entrada: 
8 10
1 2
2 3
3 6
6 5
5 4
4 3
6 7
7 8
8 1
1 5

Saída: 
1

Entrada:
9 8
1 2
2 3
3 6
4 3
6 5
7 8
1 4
6 2

Saída: 
3
*/