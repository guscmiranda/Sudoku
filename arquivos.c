#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arquivos.h"
#include "formatacao.h"

void salvarJogo(int **matriz, char nomeArq[30]){
    FILE *arquivo;

    arquivo = fopen(nomeArq, "w");

    for(int i = 0; i < dimensoes; i++){
        for(int j = 0; j < dimensoes; j++){
            fprintf(arquivo, "%d ", matriz[i][j]);
        }
        fprintf(arquivo, "\n");
    }
    fclose(arquivo);
    printf (BLUE("\nProgresso salvo com sucesso!\n\n"));
}


int verificaJogoSalvo(char nomeArq[30], int **matriz){
    
    if (strcmp(nomeArq, "empty") == 0){
        return 0;
    }
    
    FILE *arquivo = fopen(nomeArq, "r");
    int numeroArquivo;

    for(int i = 0; i < dimensoes; i++){
        for(int j = 0; j < dimensoes; j++){
            fscanf(arquivo, "%d", &numeroArquivo);
            if(matriz[i][j] != numeroArquivo){
                fclose(arquivo);
                return 0;
            }    
        }
    }
    fclose(arquivo);
    return 1;
}

int **carregarJogo(int **matriz){
    FILE *arquivo;
    char nomeArq[30];
    int numeros;
    
    printf("\nIndique o arquivo de texto contendo o jogo: ");
    scanf("%s", nomeArq);

    arquivo = fopen(nomeArq, "r");

    while(arquivo == NULL){
        printf(RED("Nome de arquivo inválido! Digite novamente: "));
        scanf("%s", nomeArq);
        arquivo = fopen(nomeArq, "r");
    }

    for (int i = 0; i < dimensoes; i++){
        for(int j = 0; j < dimensoes; j++){
            fscanf (arquivo, "%d", &numeros);
            matriz[i][j] = numeros;
        }
    }
    fclose(arquivo);
    return matriz;
}
