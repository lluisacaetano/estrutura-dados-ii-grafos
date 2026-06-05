# Lista de Exercícios - Estrutura de Dados II

Lista de exercícios sobre **Algoritmos em Grafos** da disciplina de Estrutura de Dados II.

## Questões

| # | Problema | Algoritmo/Técnica |
|---|----------|-------------------|
| 1 | Conectar roteadores com custo mínimo | Kruskal + Union-Find (MST) |
| 2 | Validar circuito digital (sem ciclos, conexo) | DFS + Detecção de ciclos |
| 3 | Verificar se grafo é fortemente conexo | Kosaraju (SCC) |
| 4 | Contar famílias distintas por parentesco | Union-Find |
| 5 | Quase menor caminho (evitando arestas do caminho mínimo) | Dijkstra duplo |
| 6 | Rede de fibra ótica com custos de construção/remoção | Kruskal (MST) |
| 7 | Menor caminho em rede de antenas com alcance limitado | Dijkstra |
| 8 | Menor caminho com paridade de pedágios | Dijkstra + Estados (par/ímpar) |
| 9 | Quase menor caminho (variante) | Dijkstra + Grafo reverso |
| 10 | Maior peso transportável entre ilhas | Kruskal (Maximum ST) + LCA |

## Estruturas de Dados Utilizadas

- **Union-Find (DSU)**: Com compressão de caminho e união por rank
- **Grafo**: Lista de adjacência e matriz de adjacência
- **Heap/Priority Queue**: Para Dijkstra otimizado
- **LCA (Lowest Common Ancestor)**: Para consultas em árvores

## Algoritmos Implementados

- **Kruskal**: Árvore Geradora Mínima/Máxima
- **Dijkstra**: Caminho mínimo (versões ingênua e com heap)
- **Kosaraju**: Componentes Fortemente Conexas
- **DFS**: Detecção de ciclos, alcançabilidade

## Como Compilar e Executar

```bash
# Compilar uma questão específica
gcc -o questaoX QuestãoX.c

# Executar
./questaoX
```

## Estrutura do Projeto

```
TrabalhoEDII/
├── Questão1.c   # MST - Roteadores
├── Questão2.c   # Validação de Circuito
├── Questão3.c   # Grafo Fortemente Conexo
├── Questão4.c   # Contagem de Famílias
├── Questão5.c   # Quase Menor Caminho
├── Questão6.c   # Rede de Fibra Ótica
├── Questão7.c   # Rede de Antenas
├── Questão8.c   # Pedágios Par/Ímpar
├── Questão9.c   # Quase Menor Caminho v2
├── Questão10.c  # Transporte em Arquipélago
└── README.md
```

## Requisitos

- GCC compiler

## Licença

Uso acadêmico.

