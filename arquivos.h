#include <stdio.h>
#include <stdlib.h>

#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#define dimensoes 9
#define tamSubMatriz 3

void salvarJogo(int **matriz, char nomeArq[30]);

int verificaJogoSalvo(char nomeArq[30], int **matriz);

int **carregarJogo(int **matriz);

#endif