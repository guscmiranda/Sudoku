#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matriz.h"
#include "arquivos.h"
#include "comandos.h"
#include "menu.h"

void printMenu()
{
    system("clear");
    printf(MAGENTA("     SUDOKU\n"));
    printf(BLUE("0 : Sair do jogo\n"));
    printf(BLUE("1 : Gerar novo jogo\n"));
    printf(BLUE("2 : Carregar jogo\n"));
    printf(BLUE("3 : Resolver jogo\n"));
    printf(BLUE("\nDigite sua opcao: "));
}

// Base do programa. Direciona a execução de acordo com a opção do usuário.
void opcoesMenu(int **matriz)
{
    char opcao;
    char dificuldade[100];
    scanf("%c", &opcao);
    while (opcao < '0' || opcao > '3')
    {
        printf(RED("Opção inválida! Digite apenas números de 0 a 3: "));
        scanf("%c", &opcao);
    }

    switch (opcao)
    {
    case '0':
        printf(YELLOW("\nTchau!!!\n"));
        break;

    case '1':
        printf("Digite 'F' para fácil ou 'D' para Difícil: ");
        getchar();
        scanf("%s", dificuldade);

        while ((dificuldade[0] != 'F' && dificuldade[0] != 'f' && dificuldade[0] != 'D' && dificuldade[0] != 'd') || strlen(dificuldade) != 1)
        {
            getchar();
            printf(RED("Apenas as dificuldades 'F', para Fácil, e 'D', para difícil, estão disponíveis. Selecione uma delas: "));
            scanf("%s", dificuldade);
        }

        matriz = preencheMatrizAleatoria(matriz, dificuldade[0]);
        comandosJogador(matriz);
        getchar();
        printMenu();
        opcoesMenu(matriz);
        break;
    case '2':
        matriz = carregarJogo(matriz);
        printf("\n");
        system("clear");
        imprimirMatriz(matriz);
        comandosJogador(matriz);
        printMenu();
        getchar();
        opcoesMenu(matriz);
        break;
    case '3':
        matriz = carregarJogo(matriz);
        resolveMatriz(matriz);
        imprimirMatriz(matriz);
        printf(GREEN("\nJogo Resolvido!!!"));
        printf("\n");
        printf("Aperte ENTER para voltar ao menu");
        getchar();
        getchar();
        printMenu();
        opcoesMenu(matriz);
        break;
    }
}
