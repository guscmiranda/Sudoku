#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "valida.h"
#include "formatacao.h"
#include "matriz.h"

void imprimirMatriz(int **matriz);

// declara a matriz 9x9
int **declaraMatriz()
{
    int **matriz;
    matriz = malloc(dimensoes * sizeof(int *));

    for (int i = 0; i < dimensoes; i++)
    {
        matriz[i] = malloc(dimensoes * sizeof(int));
    }
    return matriz;
}

int **geraCopia(int **matrizOriginal, int **matrizCopia)
{
    for (int i = 0; i < dimensoes; i++)
    {
        for (int j = 0; j < dimensoes; j++)
        {
            matrizCopia[i][j] = matrizOriginal[i][j];
        }
    }
    return matrizCopia;
}

int **zeraMatriz(int **matriz)
{
    for (int i = 0; i < dimensoes; i++)
    {
        for (int j = 0; j < dimensoes; j++)
        {
            matriz[i][j] = 0;
        }
    }
    return matriz;
}

// Libera a memória alocada para a matriz
void liberaMemoriaMatriz(int **matriz)
{

    for (int i = 0; i < dimensoes; i++)
    {
        free(matriz[i]);
    }

    free(matriz);
}

int resolveMatriz(int **matriz)
{
    int lins, cols;
    int posicaoVazia = 0;

    for (lins = 0; lins < dimensoes && !posicaoVazia; lins++)
    { // Guarda a linha que parar o loop
        for (cols = 0; cols < dimensoes && !posicaoVazia; cols++)
        { // Guarda a coluna que parar o loop
            if (matriz[lins][cols] == 0)
            {
                posicaoVazia = 1;
            }
        }
    }

    lins -= 1;
    cols -= 1;

    if (!posicaoVazia)
    { // Verifica se o sudoku está completo
        return 1;
    }

    for (int numero = 1; numero <= dimensoes; numero++)
    { // Percorre numeros de 1 a 9
        if (localValido(matriz, lins, cols, numero))
        { // Testa se determinado numero pode ser colocado na matriz[linha][coluna]
            matriz[lins][cols] = numero;

            if (resolveMatriz(matriz))
            { // Tenta resolver com o numero atual do loop
                return 1;
            }
            else
            {
                matriz[lins][cols] = 0; // Se não der certo ele é apagado (substituído por zero)
            }
        }
    }

    return 0; // Matriz não tem resolução
}

// Gera os numeros da matriz aleatoriamente.
int **preencheMatrizAleatoria(int **matriz, char dificuldade)
{

    srand(time(NULL));

    int posicoesPreenchidas;
    int numeroAleatorio;
    int valorDaPosicao;
    int m, n;

    matriz = zeraMatriz(matriz);
    int **copiaMatriz = declaraMatriz();

    if (dificuldade == 'F' || dificuldade == 'f')
    {
        posicoesPreenchidas = 4;
    }
    else if (dificuldade == 'D' || dificuldade == 'd')
    {
        posicoesPreenchidas = 1;
    }

    // As subMatrizes são vistas como uma matriz 3x3
    for (int k = 0; k < tamSubMatriz; k++)
    { // Desloca as linhas da matriz 3x3 formada por subMatrizes
        for (int p = 0; p < tamSubMatriz; p++)
        {                                            // Desloca as colunas da matriz 3x3 formada por subMatrizes
            numeroAleatorio = rand() % tamSubMatriz; // Seleciona um numero de 0 a 2
            posicoesPreenchidas += numeroAleatorio;  // Define o intervalo desejado de acordo com a dificuldade

            for (int i = 0; i < posicoesPreenchidas; i++)
            {
                m = (rand() % tamSubMatriz) + (k * tamSubMatriz); // linha aleatoria + submatriz. Dessa forma, os sorteios ocorrem em todo o tabuleiro
                n = (rand() % tamSubMatriz) + (p * tamSubMatriz); // coluna aleatoria + submatriz.  --------------------------------------------------
                while (localVazio(matriz, m, n) != 1)
                { // Verifica se o local está vazio para que nenhum número seja sobreposto
                    m = (rand() % tamSubMatriz) + (k * tamSubMatriz);
                    n = (rand() % tamSubMatriz) + (p * tamSubMatriz);
                }

                valorDaPosicao = (rand() % dimensoes) + 1; // Sorteia um valor de 1 a 9 para colocar na posição aleatória definida acima
                while (!localValido(matriz, m, n, valorDaPosicao))
                { // Verifica se o número não repete na linha, coluna ou região
                    valorDaPosicao = (rand() % dimensoes) + 1;
                }
                matriz[m][n] = valorDaPosicao;
                system("clear");
                imprimirMatriz(matriz);
                printf("\n");
                usleep(80000);
                copiaMatriz = geraCopia(matriz, copiaMatriz); // Verifica, por meio de uma cópia, se a matriz possui solução
                while (resolveMatriz(copiaMatriz) != 1)
                {
                    valorDaPosicao = (rand() % dimensoes) + 1;
                    while (!localValido(matriz, m, n, valorDaPosicao))
                    { // Verifica se o número não repete na linha, coluna ou região
                        valorDaPosicao = (rand() % dimensoes) + 1;
                    }
                    matriz[m][n] = valorDaPosicao;
                    copiaMatriz = geraCopia(matriz, copiaMatriz);
                }
            }
            posicoesPreenchidas -= numeroAleatorio; // reseta o valor de posicoesPreenchidas para que o intervalo não mude
        }
    }

    liberaMemoriaMatriz(copiaMatriz);
    return matriz;
}

void imprimirMatriz(int **matriz)
{

    printf("%s", TAB_TL);
    for (int i = 0; i < 23; i++)
    {
        if (i == 7 || i == 15)
        {
            printf("%s", TAB_TJ);
        }
        else
        {
            printf("%s", TAB_HOR);
        }
    }
    printf("%s", TAB_TR);
    printf("\n");
    for (int i = 0; i < 9; i++)
    {
        printf("%s ", TAB_VER);
        for (int j = 0; j < 9; j++)
        {
            if (matriz[i][j] == 0)
            {
                printf("- ");
            }
            else
            {
                printf("%d ", matriz[i][j]);
            }
            if ((j + 1) % 3 == 0)
            {
                printf("%s ", TAB_VER);
            }
        }
        printf("\n");
        if ((i + 1) % 3 == 0 && i != 8)
        {
            printf("%s", TAB_ML);
            for (int k = 0; k < 23; k++)
            {
                if (k == 7 || k == 15)
                {
                    printf("%s", TAB_MJ);
                }
                else
                {
                    printf("%s", TAB_HOR);
                }
            }
            printf("%s\n", TAB_MR);
        }
    }
    printf("%s", TAB_BL);
    for (int k = 0; k < 23; k++)
    {
        if (k == 7 || k == 15)
        {
            printf("%s", TAB_BJ);
        }
        else
        {
            printf("%s", TAB_HOR);
        }
    }
    printf("%s", TAB_BR);
}
