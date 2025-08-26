#include <stdio.h>
#include <stdlib.h>
#include "valida.h"


int localValido(int **matriz, int lins, int cols, int valorDaPosicao){
    // Verifica linhas
    for(int i = 0; i < dimensoes; i++){
        if(valorDaPosicao == matriz[lins][i]){
            return 0;
        }
        // Verifica colunas 
        if(valorDaPosicao == matriz[i][cols]){
            return 0;
        }
    }

    // Verifica se existem repetições na submatriz
    int linha = ((lins/tamSubMatriz) * tamSubMatriz);
    int coluna = ((cols/tamSubMatriz) * tamSubMatriz);
    
    for(int i = 0; i < tamSubMatriz; i++){
        for(int j = 0; j < tamSubMatriz; j++){
            if(matriz[i + linha][j + coluna] == valorDaPosicao){
                return 0;
            }
        }
    }
    return 1;
}

int erroLinha(int **matriz, int lins, int valorDaPosicao){
    for(int i = 0; i < dimensoes; i++){
        if(valorDaPosicao == matriz[lins][i]){
            return lins;
        }
    }
    return -1;
    
}
int erroColuna(int **matriz, int cols, int valorDaPosicao){
    for(int i = 0; i < dimensoes; i++){
        if(valorDaPosicao == matriz[i][cols]){
            return cols;
        }
    }
    return -1;
}

int localVazio(int **matriz, int m, int n){
    // Verifica se a posição está livre
    if (matriz[m][n] != 0){
        return 0;
    }
    
    return 1;
}

int sudokuCompleto(int **matriz){
    for(int i = 0; i < dimensoes; i++){
        for(int j = 0; j < dimensoes; j++){
            if(matriz[i][j] == 0){
                return 0;
            }
        }
    }
    return 1;
}
