#ifndef HEALKRISTIN_H
#define HEALKRISTIN_H

#include <stdio.h>
#include "Unionfind.h"

typedef struct No {
    int city;
    struct No *next;
} No;

int extensaoexists(char *filename, char *extensao);

void freeGrafo(No **grafo, int C);

void uffrees(UnionFind uf);

void fcloses(FILE *questsFILE, FILE *positionFILE, FILE *mapFILE);

void doTask1(UnionFind *uf,
             FILE *resultsFILE,
             int *firstOutput);

void doTask2(UnionFind *uf,
             int C,
             FILE *resultsFILE,
             int *firstOutput);
void doTask3(UnionFind *uf,
             int *X,
             int *Y,
             int C,
             int city,
             FILE *resultsFILE,
             int *firstOutput);
void doTask4(UnionFind *uf,
             int *X,
             int *Y,
             int C,
             int city,
             FILE *resultsFILE,
             int *firstOutput);

void inserirLigacao(No **ligacoes, int a, int b);

long long distancia2(int c1, int c2, int *X, int *Y);

void doTask5(UnionFind *uf,
             No **grafo,
             int *X,
             int *Y,
             int C,
             FILE *resultsFILE,
             int *firstOutput);

void doTask6(UnionFind *uf,
             No **grafo,
             int *X,
             int *Y,
             int C,
             int city,
             FILE *resultsFILE,
             int *firstOutput);

#endif
