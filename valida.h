#ifndef VALIDA_H
#define VALIDA_H

#define dimensoes 9
#define tamSubMatriz 3


int localValido(int **matriz, int lins, int cols, int valorDaPosicao);

int erroLinha(int **matriz, int lins, int valorDaPosicao);

int erroColuna(int **matriz, int cols, int valorDaPosicao);

int localVazio(int **matriz, int m, int n);

int sudokuCompleto(int **matriz);

#endif