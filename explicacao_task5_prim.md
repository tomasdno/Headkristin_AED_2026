# Task 5 - Algoritmo de Prim

## 1. O que a Task 5 pede

Temos várias cidades, algumas já ligadas por estradas (ficheiro `.map`). As cidades ligadas entre si formam clusters. A Task 5 pede:

- o comprimento mínimo total de cabo para que fique tudo num só cluster;
- as ligações novas que é preciso fazer para isso.

Formato de saída:

```
Task5 <total com 2 casas decimais>
<cidade menor> <cidade maior> <distância>
...
```

As ligações aparecem ordenadas pela primeira cidade e, em caso de empate, pela segunda.

## 2. A ideia

Pensamos no mapa como um grafo onde todas as cidades estão ligadas a todas:

- se já existe estrada entre duas cidades, essa ligação custa **0** (não é preciso cabo);
- entre quaisquer outras duas cidades, o custo é a **distância** entre elas.

A árvore de custo mínimo (MST) deste grafo liga todas as cidades gastando o mínimo possível. As ligações de custo 0 são estradas que já existiam. As restantes são exatamente o cabo novo que a Task 5 quer.

Para calcular a árvore usamos o **algoritmo de Prim**.

## 3. Como funciona o Prim

Começamos com uma árvore só com a cidade 1 e vamos juntando cidades, uma de cada vez. Para cada cidade que ainda não está na árvore guardamos:

| Vetor          | Significado                                                    |
|----------------|----------------------------------------------------------------|
| `custo[i]`     | o que custa ligar a cidade `i` à árvore (distância ao quadrado) |
| `pai[i]`       | a cidade da árvore a que `i` ficaria ligada                     |
| `naArvore[i]`  | 1 se a cidade `i` já está na árvore, 0 se não                   |

No início `custo[i] = LLONG_MAX` (infinito) para todas, exceto `custo[1] = 0`.

Depois repetimos C vezes:

1. Escolher a cidade `v` fora da árvore com o menor `custo`.
2. Pôr `v` na árvore.
3. Se `v` e `pai[v]` estão em clusters diferentes (vemos com `findroot` do union-find), é preciso cabo novo: somamos a distância ao total e guardamos a ligação.
4. Atualizar os custos das cidades que ainda estão fora da árvore:
   - vizinhos de `v` por estrada (percorrendo a lista `grafo[v]`): ficam com custo 0 e `pai = v`;
   - restantes cidades: se a distância a `v` for menor que o custo atual, passam a ter esse custo e `pai = v`.

### Porque se usa a distância ao quadrado

Para comparar distâncias não é preciso a raiz quadrada: se `d1² < d2²` então `d1 < d2`. Assim trabalhamos só com inteiros (`long long`), que é mais rápido e não tem erros de arredondamento. A raiz (`sqrt`) só se calcula na altura de somar ao total e de escrever no ficheiro.

### Porque se usa o findroot no passo 3

Podia parecer que bastava ver se `custo[v] > 0`. Mas se duas cidades de clusters diferentes tiverem as mesmas coordenadas, a distância é 0 e mesmo assim é uma ligação nova. Com o `findroot` não há dúvidas: se as duas cidades estão em clusters diferentes, a ligação é nova.

## 4. Onde ficam guardadas as ligações novas

As ligações novas ficam numa **lista de adjacências** chamada `ligacoes`, que usa o mesmo `struct No` do grafo:

```c
typedef struct No {
    int city;
    struct No *next;
} No;
```

- `ligacoes[a]` é a lista das cidades `b` a que `a` ficou ligada por cabo novo.
- Cada ligação é guardada **só uma vez**, na lista da cidade de menor índice. A ligação (7, 10) fica em `ligacoes[7]` com `city = 10`.
- A função `inserirLigacao` mete cada nova cidade no sítio certo, por isso cada lista está sempre ordenada.

Assim, para escrever o resultado já pela ordem pedida, basta:

```c
for (int i = 1; i <= C; i++) {
    for (No *aux = ligacoes[i]; aux != NULL; aux = aux->next) {
        // escreve i, aux->city e a distância
    }
}
```

Não é preciso `qsort`. No fim a lista é libertada com a função `freeGrafo`, que já existia.

## 5. Exemplo passo a passo

Ficheiro `.map` (4 cidades, 1 estrada entre 1 e 2):

```
4 1
1 2
```

Ficheiro `.position`:

```
10 10
1 1 1
2 2 1
3 5 1
4 5 4
```

Clusters: {1, 2}, {3}, {4}.

| Passo | Entra | pai | Cabo novo?          | Atualizações                                 |
|-------|-------|-----|---------------------|----------------------------------------------|
| 1     | 1     | -   | não (é a primeira)  | 2: custo 0 (estrada); 3: 16; 4: 25           |
| 2     | 2     | 1   | não (mesmo cluster) | 3: 9 (pai 2); 4: 18 (pai 2)                  |
| 3     | 3     | 2   | sim, 3.00           | 4: 9 (pai 3)                                 |
| 4     | 4     | 3   | sim, 3.00           | -                                            |

(Os custos da tabela são distâncias ao quadrado.)

Resultado:

```
Task5 6.00
2 3 3.00
3 4 3.00
```

## 6. Funções novas

| Função            | O que faz                                                                 |
|-------------------|---------------------------------------------------------------------------|
| `distancia2`      | devolve a distância ao quadrado entre duas cidades                        |
| `inserirLigacao`  | guarda a ligação (a, b) na lista de `a`, mantendo a lista ordenada        |
| `doTask5`         | faz o Prim, guarda as ligações novas e escreve o resultado                |

O `doTask5` passou a receber também o `grafo` (as estradas), por isso no `main` a chamada ficou:

```c
doTask5(&uf, grafo, X, Y, C, resultsFILE, &firstOutput);
```

## 7. Complexidade

- **Tempo:** O(C²). Há C passos e em cada um percorremos as C cidades para escolher a mais barata e para atualizar os custos.
- **Memória extra:** O(C). Só os vetores `custo`, `pai`, `naArvore` e a lista `ligacoes`, que tem no máximo (número de clusters - 1) nós.

A versão anterior (Kruskal) guardava todos os pares de cidades possíveis, cerca de C²/2 arestas, e ordenava-os. O Prim evita isso, porque calcula as distâncias na hora em vez de as guardar.

## 8. Casos especiais

- **Já há só um cluster:** nenhuma ligação é nova, a saída é só `Task5 0.00`.
- **Só uma cidade:** o mesmo, `Task5 0.00`.
- **Falha de memória:** escreve `Task5 -2`.
