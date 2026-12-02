#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

#include "Unionfind.h"
#include "Healkristin.h"

int extensaoexists(char *filename,  char*extensao){
    int lenfilename = strlen(filename);
    int lenextensao = strlen(extensao);
    if(lenfilename < lenextensao){
        return 0;
    }
    return strcmp(filename + lenfilename - lenextensao, extensao) == 0; 
}

void freeGrafo(No **grafo, int C) {
    for (int i = 1; i <= C; i++) {
        No *atual = grafo[i];
        while (atual != NULL) {
            No *temp = atual;
            atual = atual->next;
            free(temp);
        }
    }
    free(grafo);
}

void uffrees(UnionFind uf){
    free(uf.parent);
    free(uf.size);
}
void fcloses(FILE *questsFILE, FILE *positionFILE, FILE *mapFILE){
    fclose(questsFILE);
    fclose(mapFILE);
    fclose(positionFILE);
}

void doTask1(UnionFind *uf, FILE *resultsFILE, int *firstOutput){

    if(!*firstOutput){
        fprintf(resultsFILE, "\n");
    }
    fprintf(resultsFILE, "Task1 %d\n", uf->count);
    *firstOutput = 0;
}

void doTask2(UnionFind *uf, int C, FILE *resultsFILE, int* firstOutput) {

    int *task2_root=calloc(C + 1, sizeof(int));

    if (task2_root == NULL) {
        return;
    }

    if(!*firstOutput){
        fprintf(resultsFILE, "\n");
    }
    fprintf(resultsFILE, "Task2 %d\n", uf->count);
    *firstOutput = 0;

    for(int i = 1; i <= C; i++) {
        int root = findroot(uf, i);

        if(task2_root[root] == 0){
            fprintf(resultsFILE, "Cluster:");

                for(int j = 1; j <= C; j++) {
                    if(findroot(uf, j) == root){
                        fprintf(resultsFILE, " %d", j);
                    }
                }
            fprintf(resultsFILE, "\n");

            task2_root[root] = 1; // Aqui assinalo final da lista
        }
    }  

    free(task2_root);
}

void doTask3(UnionFind *uf, int *X, int *Y, int C, int city, FILE *resultsFILE, int* firstOutput) {
    if(!*firstOutput){
        fprintf(resultsFILE, "\n");
    }
    *firstOutput = 0;

    if(city < 1 || city > C || uf->count == 1){
        fprintf(resultsFILE, "Task3 %d -2\n", city);
        return;
    }

    int rootcity = findroot(uf, city);
    int bestroot = -1;
    long long bestdistance = -1;

    for(int i=1; i <= C; i++){

        if (i == city) {
            continue;
        }
        if(findroot(uf, i) == rootcity){
            continue;
        }
        long long distanceX = (long long)(X[city] - X[i]);
        long long distanceY = (long long)(Y[city] - Y[i]);

        long long distance = (distanceX * distanceX + distanceY * distanceY);

        if(bestdistance < 0 || distance < bestdistance || (distance == bestdistance && i < bestroot)){
            bestdistance = distance;
            bestroot = i;
        }
    }
    fprintf(resultsFILE, "Task3 %d %d\n", city, bestroot);
}

void doTask4 (UnionFind *uf, int *X, int *Y, int C, int city, FILE *resultsFILE, int *FisrtOutput) {
    if(!*FisrtOutput){
        fprintf(resultsFILE, "\n");
    }
    *FisrtOutput = 0;

    if(city < 1 || city > C || uf->count == 1){
        fprintf(resultsFILE, "Task4 %d -2\n", city);
        return;

    }

    int rootcity = findroot(uf, city);
    int *roots = malloc((C + 1) * sizeof(int));
    if (roots == NULL) {
        fprintf(resultsFILE, "Task4 %d -2\n", city);
        return;
    }

    for (int i = 1; i <= C; i++) {
        roots[i] = findroot(uf, i);
    }

    long long bestdistance = -1;
    int bestroot = -1;

    for (int i = 1; i <=C; i++){

        if(roots[i] != rootcity){
            continue;
        }
        for(int j = 1; j <= C; j++){
            if(roots[j] == rootcity){
                continue;

            }
            long long distanceX = (long long)(X[i] - X[j]);
            long long distanceY = (long long)(Y[i] - Y[j]);
            long long distance = (distanceX * distanceX + distanceY * distanceY);
            if(bestdistance < 0 || distance < bestdistance || (distance == bestdistance && j < bestroot)){
                bestdistance = distance;
                bestroot = j;

            }

        }
    }
    free(roots);
    fprintf(resultsFILE, "Task4 %d %d\n", city, bestroot);    
}

// Guarda a ligacao (a, b) na lista da cidade a.
// A lista fica sempre ordenada por b, para depois ser so imprimir.
void inserirLigacao(No **ligacoes, int a, int b) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) {
        return;
    }
    novo->city = b;

    // se a lista esta vazia ou b e o mais pequeno, fica no inicio
    if (ligacoes[a] == NULL || b < ligacoes[a]->city) {
        novo->next = ligacoes[a];
        ligacoes[a] = novo;
        return;
    }

    No *atual = ligacoes[a];
    while (atual->next != NULL && atual->next->city < b) {
        atual = atual->next;
    }
    novo->next = atual->next;
    atual->next = novo;
}

long long distancia2(int c1, int c2, int *X, int *Y) {
    long long dx = (long long)(X[c1] - X[c2]);
    long long dy = (long long)(Y[c1] - Y[c2]);
    return dx * dx + dy * dy;
}

// Task5 com o algoritmo de Prim.
// As estradas que ja existem (grafo) custam 0, entre quaisquer outras duas
// cidades o custo e a distancia entre elas. A arvore minima que sai daqui
// tem como ligacoes novas exatamente o cabo minimo para ficar 1 so cluster.
// As ligacoes novas ficam guardadas numa lista de adjacencias (ligacoes),
// sempre na lista da cidade de menor indice.
void doTask5(UnionFind *uf, No **grafo, int *X, int *Y, int C, FILE *resultsFILE, int *firstOutput) {
    if (!*firstOutput) {
        fprintf(resultsFILE, "\n");
    }
    *firstOutput = 0;

    long long *custo = malloc((C + 1) * sizeof(long long)); // custo para entrar na arvore
    int *pai = malloc((C + 1) * sizeof(int));                // cidade da arvore a que liga
    int *naArvore = calloc(C + 1, sizeof(int));
    No **ligacoes = calloc(C + 1, sizeof(No*));

    if (custo == NULL || pai == NULL || naArvore == NULL || ligacoes == NULL) {
        free(custo);
        free(pai);
        free(naArvore);
        free(ligacoes);
        fprintf(resultsFILE, "Task5 -2\n");
        return;
    }

    for (int i = 1; i <= C; i++) {
        custo[i] = LLONG_MAX;
        pai[i] = 0;
    }
    custo[1] = 0; // comecamos pela cidade 1

    double total = 0.0;

    for (int passo = 0; passo < C; passo++) {
        // escolher a cidade fora da arvore com menor custo
        int v = 0;
        for (int i = 1; i <= C; i++) {
            if (!naArvore[i] && (v == 0 || custo[i] < custo[v])) {
                v = i;
            }
        }
        naArvore[v] = 1;

        // se v e pai[v] estao em clusters diferentes e preciso cabo novo
        if (pai[v] != 0 && findroot(uf, v) != findroot(uf, pai[v])) {
            total += sqrt((double)custo[v]);
            if (pai[v] < v) {
                inserirLigacao(ligacoes, pai[v], v);
            } else {
                inserirLigacao(ligacoes, v, pai[v]);
            }
        }

        // vizinhos por estrada: entram de graca
        for (No *aux = grafo[v]; aux != NULL; aux = aux->next) {
            int w = aux->city;
            if (!naArvore[w]) {
                custo[w] = 0;
                pai[w] = v;
            }
        }

        // restantes cidades: ver se ficam mais perto atraves de v
        for (int w = 1; w <= C; w++) {
            if (naArvore[w]) {
                continue;
            }
            long long d = distancia2(v, w, X, Y);
            if (d < custo[w]) {
                custo[w] = d;
                pai[w] = v;
            }
        }
    }

    fprintf(resultsFILE, "Task5 %.2f\n", total);
    for (int i = 1; i <= C; i++) {
        for (No *aux = ligacoes[i]; aux != NULL; aux = aux->next) {
            int j = aux->city;
            fprintf(resultsFILE, "%d %d %.2f\n", i, j, sqrt((double)distancia2(i, j, X, Y)));
        }
    }

    free(custo);
    free(pai);
    free(naArvore);
    freeGrafo(ligacoes, C);
}

// ==================== TASK 6 (Estilo Lab06: Stack + DFS) ====================

// Tal como no Lab06 (stack.c), criamos uma pilha simples para guardar estados
typedef struct {
    int top;
    unsigned capacity;
    void **array;
} Stack;

Stack* createStack(unsigned capacity) {
    Stack *s = malloc(sizeof(Stack));
    if (s == NULL) {
        return NULL;
    }
    s->capacity = capacity;
    s->top = -1;
    s->array = malloc(capacity * sizeof(void*));
    if (s->array == NULL) {
        free(s);
        return NULL;
    }
    return s;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, void *item) {
    if (s->top == (int)s->capacity - 1) {
        return;
    }
    s->array[++s->top] = item;
}

void* pop(Stack *s) {
    if (isEmpty(s)) {
        return NULL;
    }
    return s->array[s->top--];
}

void deleteStack(Stack *s) {
    free(s->array);
    free(s);
}

// Estrutura que guarda uma ligacao (cabo novo) que a equipa tem de reparar
typedef struct {
    int a;
    int b;
    double dist;
} Cabo;

// Tal como o Board no Lab06 (board.c), o Estado guarda a situacao atual da procura:
// - onde a equipa esta (cidadeAtual)
// - que cabos ja reparou (usado[]) e por que ordem/sentido (ordem[], sentido[])
// - qual foi a ultima jogada tentada neste nivel (lastplay), para o getNewMove saber continuar
typedef struct {
    int cidadeAtual;
    int reparados;       // equivalente ao queensPlaced do Lab06
    double extra;        // distancia extra percorrida sem por cabo
    int lastplay;        // equivalente ao lastplay do Lab06 (-1 no inicio; 0..2*M-1)
    int *usado;          // 1 se o cabo i ja foi reparado, 0 se nao
    int *ordem;          // indice dos cabos pela ordem em que foram reparados
    int *sentido;        // 0 se reparou de a->b, 1 se reparou de b->a
} Estado;

// Equivalente ao initBoard() do Lab06
Estado* initEstado(int M, int startCity) {
    Estado *e = malloc(sizeof(Estado));
    if (e == NULL) {
        return NULL;
    }
    e->cidadeAtual = startCity;
    e->reparados = 0;
    e->extra = 0.0;
    e->lastplay = -1;
    e->usado = calloc(M, sizeof(int));
    e->ordem = calloc(M, sizeof(int));
    e->sentido = calloc(M, sizeof(int));
    if (e->usado == NULL || e->ordem == NULL || e->sentido == NULL) {
        free(e->usado);
        free(e->ordem);
        free(e->sentido);
        free(e);
        return NULL;
    }
    return e;
}

// Equivalente ao copyBoard() do Lab06
Estado* copyEstado(Estado *orig, int M) {
    Estado *copy = initEstado(M, orig->cidadeAtual);
    if (copy == NULL) {
        return NULL;
    }
    copy->reparados = orig->reparados;
    copy->extra = orig->extra;
    copy->lastplay = orig->lastplay;
    for (int i = 0; i < M; i++) {
        copy->usado[i] = orig->usado[i];
        copy->ordem[i] = orig->ordem[i];
        copy->sentido[i] = orig->sentido[i];
    }
    return copy;
}

// Equivalente ao deleteBoard() do Lab06
void deleteEstado(Estado *e) {
    if (e == NULL) {
        return;
    }
    free(e->usado);
    free(e->ordem);
    free(e->sentido);
    free(e);
}

// Equivalente ao allQueensPlaced() do Lab06: verifica se todos os M cabos ja foram reparados
int allCabosReparados(Estado *e, int M) {
    return e->reparados == M;
}

// Equivalente ao getNewBoardMove() do Lab06:
// Procura a proxima jogada disponivel a partir de lastplay + 1.
// Cada cabo k tem 2 formas de ser reparado:
//   jogada 2*k     -> ir para cabo[k].a e reparar ate cabo[k].b (sentido 0)
//   jogada 2*k + 1 -> ir para cabo[k].b e reparar ate cabo[k].a (sentido 1)
int getNewMove(Estado *e, int M, int *newplay) {
    for (int p = e->lastplay + 1; p < 2 * M; p++) {
        int caboIdx = p / 2;
        if (!e->usado[caboIdx]) {
            *newplay = p;
            return 1;
        }
    }
    return 0;
}

// Equivalente ao makeBoardMove() do Lab06:
// Faz uma copia do estado atual e aplica a jogada (repara o cabo escolhido)
Estado* makeMove(Estado *e, int M, int play, Cabo *cabos, int *X, int *Y) {
    Estado *novo = copyEstado(e, M);
    if (novo == NULL) {
        return NULL;
    }
    int k = play / 2;
    int dir = play % 2; // 0: a -> b, 1: b -> a

    int inicioCabo = (dir == 0) ? cabos[k].a : cabos[k].b;
    int fimCabo    = (dir == 0) ? cabos[k].b : cabos[k].a;

    // se nao estamos no inicio do cabo, temos de viajar ate la (distancia extra)
    if (novo->cidadeAtual != inicioCabo) {
        novo->extra += sqrt((double)distancia2(novo->cidadeAtual, inicioCabo, X, Y));
    }

    // reparar o cabo k
    novo->usado[k] = 1;
    novo->ordem[novo->reparados] = k;
    novo->sentido[novo->reparados] = dir;
    novo->reparados++;
    novo->cidadeAtual = fimCabo;
    novo->lastplay = -1; // no novo estado ainda nao tentamos nenhuma jogada seguinte

    return novo;
}

// Equivalente ao thereisHope() do Lab06:
// Se a distancia extra que ja gastamos for maior ou igual a melhor solucao encontrada
// ate agora (melhorExtra), nao vale a pena continuar por este caminho!
int thereisHope(Estado *e, double melhorExtra) {
    return e->extra < melhorExtra;
}

// Calcula os mesmos cabos novos da Task5 (com o algoritmo de Prim) e guarda-os num vetor
Cabo* calcularCabosTask5(UnionFind *uf, No **grafo, int *X, int *Y, int C, int *numCabos) {
    *numCabos = 0;

    long long *custo = malloc((C + 1) * sizeof(long long));
    int *pai = malloc((C + 1) * sizeof(int));
    int *naArvore = calloc(C + 1, sizeof(int));
    Cabo *cabos = malloc(C * sizeof(Cabo));

    if (custo == NULL || pai == NULL || naArvore == NULL || cabos == NULL) {
        free(custo);
        free(pai);
        free(naArvore);
        free(cabos);
        return NULL;
    }

    for (int i = 1; i <= C; i++) {
        custo[i] = LLONG_MAX;
        pai[i] = 0;
    }
    custo[1] = 0;

    for (int passo = 0; passo < C; passo++) {
        int v = 0;
        for (int i = 1; i <= C; i++) {
            if (!naArvore[i] && (v == 0 || custo[i] < custo[v])) {
                v = i;
            }
        }
        naArvore[v] = 1;

        if (pai[v] != 0 && findroot(uf, v) != findroot(uf, pai[v])) {
            int a = (pai[v] < v) ? pai[v] : v;
            int b = (pai[v] < v) ? v : pai[v];
            cabos[*numCabos].a = a;
            cabos[*numCabos].b = b;
            cabos[*numCabos].dist = sqrt((double)custo[v]);
            (*numCabos)++;
        }

        for (No *aux = grafo[v]; aux != NULL; aux = aux->next) {
            int w = aux->city;
            if (!naArvore[w]) {
                custo[w] = 0;
                pai[w] = v;
            }
        }

        for (int w = 1; w <= C; w++) {
            if (naArvore[w]) {
                continue;
            }
            long long d = distancia2(v, w, X, Y);
            if (d < custo[w]) {
                custo[w] = d;
                pai[w] = v;
            }
        }
    }

    free(custo);
    free(pai);
    free(naArvore);
    return cabos;
}

// Equivalente ao DFS() do Lab06 (dfs.c):
// Usa uma pilha (Stack) para explorar a arvore de possiveis ordens de reparacao dos cabos
Estado* DFS_Task6(int M, int startCity, Cabo *cabos, int *X, int *Y, double *melhorExtraOut) {
    Stack *stack = createStack(M + 2);
    if (stack == NULL) {
        return NULL;
    }

    Estado *inicial = initEstado(M, startCity);
    if (inicial == NULL) {
        deleteStack(stack);
        return NULL;
    }

    push(stack, inicial);

    Estado *melhorSolucao = NULL;
    double melhorExtra = 1e18; // infinito inicial

    while (!isEmpty(stack)) {
        Estado *current = (Estado*)pop(stack);

        while (1) {
            // Ja reparamos todos os cabos? (como allQueensPlaced no Lab06)
            if (allCabosReparados(current, M)) {
                double extraFinal = current->extra;
                // somar a viagem de regresso a cidade de partida
                if (current->cidadeAtual != startCity) {
                    extraFinal += sqrt((double)distancia2(current->cidadeAtual, startCity, X, Y));
                }

                if (extraFinal < melhorExtra) {
                    melhorExtra = extraFinal;
                    if (melhorSolucao != NULL) {
                        deleteEstado(melhorSolucao);
                    }
                    melhorSolucao = copyEstado(current, M);
                }

                // ja chegamos ao fim deste ramo, libertamos e voltamos atras na pilha
                deleteEstado(current);
                break;
            }

            // Procurar proxima jogada neste estado
            int play;
            int thereArePlaysToMake = getNewMove(current, M, &play);

            if (thereArePlaysToMake == 0) {
                // Nao ha mais jogadas neste estado: limpamos e recuamos (backtrack)
                deleteEstado(current);
                break;
            } else {
                // Registar que esta jogada ja foi tentada neste estado (boardSetLastPlay do Lab06)
                current->lastplay = play;

                // Fazer a jogada num novo estado (makeBoardMove do Lab06)
                Estado *nextEstado = makeMove(current, M, play, cabos, X, Y);

                // Verificar se vale a pena continuar por este ramo (thereisHope do Lab06)
                if (!thereisHope(nextEstado, melhorExtra)) {
                    deleteEstado(nextEstado);
                } else {
                    // Guardamos o estado atual na pilha para tentar outras jogadas depois
                    // e avancamos em profundidade para o nextEstado
                    push(stack, current);
                    current = nextEstado;
                }
            }
        }
    }

    deleteStack(stack);
    *melhorExtraOut = melhorExtra;
    return melhorSolucao;
}

void doTask6(UnionFind *uf, No **grafo, int *X, int *Y, int C, int city, FILE *resultsFILE, int *firstOutput) {
    if (!*firstOutput) {
        fprintf(resultsFILE, "\n");
    }
    *firstOutput = 0;

    // Se a cidade nao existe ou se so ha 1 cluster (nao ha cabos a reparar) -> problema mal definido (-2)
    if (city < 1 || city > C || uf->count == 1) {
        fprintf(resultsFILE, "Task6 %d -2\n", city);
        return;
    }

    int M = 0;
    Cabo *cabos = calcularCabosTask5(uf, grafo, X, Y, C, &M);
    if (cabos == NULL || M == 0) {
        free(cabos);
        fprintf(resultsFILE, "Task6 %d -2\n", city);
        return;
    }

    double melhorExtra = 0.0;
    Estado *solucao = DFS_Task6(M, city, cabos, X, Y, &melhorExtra);
    if (solucao == NULL) {
        free(cabos);
        fprintf(resultsFILE, "Task6 %d -2\n", city);
        return;
    }

    // Escrever cabeçalho: Task6 <distancia adicional sem cabo>
    fprintf(resultsFILE, "Task6 %.2f\n", melhorExtra);

    // Imprimir todos os passos do percurso pela ordem em que a equipa viaja
    int atual = city;
    for (int i = 0; i < M; i++) {
        int k = solucao->ordem[i];
        int dir = solucao->sentido[i];
        int inicioCabo = (dir == 0) ? cabos[k].a : cabos[k].b;
        int fimCabo    = (dir == 0) ? cabos[k].b : cabos[k].a;

        // 1) Se nao estamos no inicio do cabo, imprimir passo de transicao ate la
        if (atual != inicioCabo) {
            double dTrans = sqrt((double)distancia2(atual, inicioCabo, X, Y));
            fprintf(resultsFILE, "%d %d %.2f\n", atual, inicioCabo, dTrans);
        }

        // 2) Imprimir o passo de restauro do cabo
        fprintf(resultsFILE, "%d %d %.2f\n", inicioCabo, fimCabo, cabos[k].dist);
        atual = fimCabo;
    }

    // 3) Se no fim nao estamos na cidade de partida, imprimir viagem de regresso
    if (atual != city) {
        double dRegresso = sqrt((double)distancia2(atual, city, X, Y));
        fprintf(resultsFILE, "%d %d %.2f\n", atual, city, dRegresso);
    }

    deleteEstado(solucao);
    free(cabos);
}


int main(int argc, char *argv[]){
     //-------Invocação:1.2------//
    if(argc != 4){
        return 0;
    }
    
    if (!extensaoexists(argv[1], ".quests") || 
        !extensaoexists(argv[2], ".map") || 
        !extensaoexists(argv[3], ".position")){

        return 0;
    }

    FILE *questsFILE = fopen(argv[1], "r");
    if(questsFILE == NULL){
        return 0;
    }
    FILE *mapFILE = fopen(argv[2], "r");
    if(mapFILE == NULL){
        fclose(questsFILE);
        return 0;
    }
    FILE *positionFILE = fopen(argv[3], "r");
    if(positionFILE == NULL){
        fclose(questsFILE);
        fclose(mapFILE);
        return 0;
    }
    //-------FIM 1.2------//

    //-------ler cabeçalho  2.2 1)------//
    int C; //nmr de cidades
    int L; //nmr de ligações


    if (fscanf(mapFILE, "%d %d", &C, &L) != 2) {
        fcloses(questsFILE, positionFILE, mapFILE);
        return 0;
    }

    if(C<1 || L<0){
        fcloses(questsFILE, positionFILE, mapFILE);
        return 0;
    }
    //-------FIM cabeçalho  2.2 1)------//

    //-------task1----------------------//
    UnionFind uf;
    uf.parent = malloc((C + 1) * sizeof(int));
    uf.size = malloc((C + 1) * sizeof(int));

    if (uf.parent == NULL || uf.size == NULL) {
        uffrees(uf);
        fcloses(questsFILE, positionFILE, mapFILE);
        return 0;
    }
    uf.count = C;
    for (int i = 1; i <= C; i++) {
        uf.parent[i] = i;
        uf.size[i] = 1;
    }



    No**grafo=calloc(C + 1, sizeof(No*));
    if (grafo == NULL) {
        uffrees(uf);
        fcloses(questsFILE, positionFILE, mapFILE);
        return 0;
    }  
    //-------FIM task1----------------------//

    //-------pares de cidades  2.2 2)------//
    for(int i = 0; i < L; i++) {
        int city1, city2;
        if (fscanf(mapFILE, "%d %d", &city1, &city2) != 2) {
            freeGrafo(grafo, C);

            uffrees(uf);
            fcloses(questsFILE, positionFILE, mapFILE);
            return 0;
        }

        if(city1 < 1 || city1 > C || city2 < 1 || city2 > C){
            freeGrafo(grafo, C);

            uffrees(uf);
            fcloses(questsFILE, positionFILE, mapFILE);
            return 0;
        }

        unionCities(&uf, city1, city2);

        No*novo1=malloc(sizeof(No));
        if (novo1 == NULL) {
            freeGrafo(grafo, C);

            uffrees(uf);
            fcloses(questsFILE, positionFILE, mapFILE);
            return 0;
        }
        novo1->city=city2;
        novo1->next=grafo[city1];
        grafo[city1]=novo1;

        No*novo2=malloc(sizeof(No));
        if (novo2 == NULL) {
            freeGrafo(grafo, C);

            uffrees(uf);
            fcloses(questsFILE, positionFILE, mapFILE);
            return 0;
        }
        novo2->city=city1;
        novo2->next=grafo[city2];
        grafo[city2]=novo2;
    }
    //-------FIM pares de cidades  2.2 2)------//

    //-------Ficheiro position: 2.3------//
    int Xmax, Ymax;
    if (fscanf(positionFILE, "%d %d", &Xmax, &Ymax) != 2) {
        freeGrafo(grafo, C);

        uffrees(uf);
        fcloses(questsFILE, positionFILE, mapFILE);
        return 0;
    }

    if (Ymax < 1 || Xmax < 1) {
        freeGrafo(grafo, C);

        uffrees(uf);
        fcloses(questsFILE, positionFILE, mapFILE);
        return 0;
    }

    int *X=calloc(C + 1, sizeof(int));
    int *Y=calloc(C + 1, sizeof(int));
    int *seen=calloc(C + 1, sizeof(int));

    if (X == NULL || Y == NULL || seen == NULL) {
        freeGrafo(grafo, C);
        free(X);
        free(Y);
        free(seen);
        uffrees(uf);
        fcloses(questsFILE, positionFILE, mapFILE);
        return 0;
    }

    for(int i=0; i<C; i++){
        int id, x, y;
    
        if (fscanf(positionFILE, "%d %d %d", &id, &x, &y) != 3) {
            freeGrafo(grafo, C);
            free(X);
            free(Y);
            free(seen);
            uffrees(uf);
            fcloses(questsFILE, positionFILE, mapFILE);
            return 0;
        }

        if(id < 1 || id > C){
            freeGrafo(grafo, C);
            free(X);
            free(Y);
            free(seen);
            uffrees(uf);
            fcloses(questsFILE, positionFILE, mapFILE);
            return 0;
        }

        if(x < 1 || x > Xmax || y < 1 || y > Ymax){
            freeGrafo(grafo, C);
            free(X);
            free(Y);
            free(seen);
            uffrees(uf);
            fcloses(questsFILE, positionFILE, mapFILE);
            return 0;
        }

        if (seen[id] == 1) {
            freeGrafo(grafo, C);
            free(X);
            free(Y);
            free(seen);
            uffrees(uf);
            fcloses(questsFILE, positionFILE, mapFILE);
            return 0;
        }
        X[id] = x;
        Y[id] = y;
        seen[id] = 1;
    }     
//-------FIM Ficheiro position: 2.3------//

//-------Ficheiro results------//
int lenQuests = strlen(argv[1]);
int lenExtQuests = strlen(".quests");
int lenExtResults = strlen(".results");

char *resultsName = malloc(
    (lenQuests - lenExtQuests + lenExtResults + 1) * sizeof(char)
);

if (resultsName == NULL) {
    free(X);
    free(Y);
    free(seen);

    uffrees(uf);
    freeGrafo(grafo, C);

    fcloses(questsFILE, positionFILE, mapFILE);

    return 0;
}

strcpy(resultsName, argv[1]);
resultsName[lenQuests - lenExtQuests] = '\0';
strcat(resultsName, ".results");

FILE *resultsFILE = fopen(resultsName, "w");

if (resultsFILE == NULL) {
    free(resultsName);
    free(X);
    free(Y);
    free(seen);
    uffrees(uf);
    freeGrafo(grafo, C);

    fcloses(questsFILE, positionFILE, mapFILE);

    return 0;
}

int firstOutput = 1;
//-------FIM Ficheiro results------//

//-------Ficheiro quests: 2.1------//
    char linha[100];

    while(fgets(linha, sizeof(linha), questsFILE) != NULL){
        char task[20];
        int city;

        int n = sscanf(linha, "%19s %d", task, &city);
        if (n < 1) {
            continue;
        }

        if (strcmp(task, "Task1")==0) {
            if (n != 1) {
                continue;
            }
            doTask1(&uf, resultsFILE, &firstOutput);
        }
        else if (strcmp(task, "Task2")==0) {
            if (n != 1) {
                continue;
            }
        //-----Task2 3.2-----//
         doTask2(&uf, C, resultsFILE, &firstOutput);  //função do Task2
        //-----Fim Task2: 3.2-----//
        }
        else if (strcmp(task, "Task3")==0) {
            if (n != 2) {
                continue;
            }   
        //-----Task3 3.3-----// 
         doTask3(&uf, X, Y, C, city, resultsFILE, &firstOutput);  //função do Task3
        //-----Fim Task3: 3.3-----//

        }
        else if (strcmp(task, "Task4")==0) {
            if (n != 2) {
                continue;
            }
            //-----Task4 3.4-----//
            doTask4(&uf, X, Y, C, city, resultsFILE, &firstOutput);  //função do Task4
           //-----Fim Task2: 3.4-----//
        
        }
        else if (strcmp(task, "Task5")==0) {
            if (n != 1) {
                continue;
            }
            //-----Task5 5.1.1-----//
            doTask5(&uf, grafo, X, Y, C, resultsFILE, &firstOutput);
            //-----Fim Task5-----//
        }
        else if (strcmp(task, "Task6")==0) {
            if (n != 2) {
                continue;
            }
            //-----Task6 5.1.2-----//
            doTask6(&uf, grafo, X, Y, C, city, resultsFILE, &firstOutput);
            //-----Fim Task6-----//
        }
        else {
        }


    }
//-------FIM 2.1------//
    free(X);
    free(Y);
    free(seen);

    uffrees(uf);
    freeGrafo(grafo, C);

    fcloses(questsFILE, positionFILE, mapFILE);
    fclose(resultsFILE);

    free(resultsName);

    return 0;
}
