#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "valida.h"
#include "formatacao.h"

#ifndef MATRIZ_H
#define MATRIZ_H

#define dimensoes 9
#define tamSubMatriz 3  

void imprimirMatriz(int **matriz);

//declara a matriz 9x9
int **declaraMatriz ();

int **geraCopia(int **matrizOriginal, int **matrizCopia);

int **zeraMatriz(int **matriz);

//Libera a memória alocada para a matriz
void liberaMemoriaMatriz (int **matriz);

int resolveMatriz(int **matriz);

//Gera os numeros da matriz aleatoriamente.
int **preencheMatrizAleatoria (int **matriz, char dificuldade);

void imprimirMatriz(int **matriz);

#endif