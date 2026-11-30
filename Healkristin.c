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
