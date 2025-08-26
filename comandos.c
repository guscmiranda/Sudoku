#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // sleep()
#include "matriz.h"
#include "valida.h"
#include "arquivos.h"
#include "comandos.h"



void comandosJogador(int **matriz){
    char comando[30];
    printf("\nDigite um comando ou indique a celula a alterar: ");
    scanf("%s", comando);
    int tamanhoComando = strlen(comando);
    char nomeArq[30] = "empty";                 //define como empty para saber se o arquivo já foi salvo ou não
    int erroL;
    int erroC;

    int **copiaMatriz = declaraMatriz();            //será usada para testar se o jogo ainda pode ser resolvido
    copiaMatriz = geraCopia(matriz, copiaMatriz);

    while( (strcmp(comando, "voltar")!= 0) && (sudokuCompleto(matriz) == 0) && (resolveMatriz(copiaMatriz))){
        copiaMatriz = geraCopia(matriz, copiaMatriz);       //sempre que tentar resolver a matriz, copiaMatriz tem que ser renovado
        if(strcmp(comando,"salvar") == 0){
            printf("Digite o nome do arquivo: ");
            scanf("%s", nomeArq);
            salvarJogo(matriz, nomeArq);
        }
    
        else{
            if(tamanhoComando == 4){
                int regiao = comando[0] - '0';  
                int linhaSubmatriz = comando[1] - '0';
                int colunaSubmatriz = comando[2] - '0';
                int numero = comando[3] - '0';

                if(regiao > 0 && regiao < 10 && linhaSubmatriz > 0 && linhaSubmatriz < 4 && colunaSubmatriz > 0 && colunaSubmatriz < 4 && numero > 0 && numero < 10){

                    int linhaMatriz;
                    int colunaMatriz;
                    if ( regiao < 4){                                                   // Converte as coordenadas para a matriz 9x9
                        linhaMatriz = linhaSubmatriz - 1;
                        colunaMatriz = colunaSubmatriz - 1 + (regiao - 1) * tamSubMatriz;       
                    } else if ( regiao < 7){
                        linhaMatriz = linhaSubmatriz + 2;
                        colunaMatriz = colunaSubmatriz - 1 + (regiao - 4) * tamSubMatriz;
                    } else{
                        linhaMatriz = linhaSubmatriz + 5;
                        colunaMatriz = colunaSubmatriz - 1 + (regiao - 7) * tamSubMatriz;
                    }
                    
                    if(localValido(matriz, linhaMatriz, colunaMatriz, numero)){         // Valida se a jogada é possivel
                        if(localVazio(matriz, linhaMatriz, colunaMatriz)){
                            matriz[linhaMatriz][colunaMatriz] = numero;
                        }
                    }else{                                                              // Diversos casos de possiveis erros
                        erroL = erroLinha(matriz, linhaMatriz, numero);
                        erroC = erroColuna(matriz, colunaMatriz, numero);
                        if(!localVazio(matriz, linhaMatriz, colunaMatriz)){
                            printf(RED("A célula %d,%d da região %d já possui valor."), linhaSubmatriz, colunaSubmatriz, regiao);
                        }
                        else if(erroL != -1){
                            printf(RED(" A linha %d já possui o valor %d."), erroL + 1, numero);
                        }
                        else if(erroC != -1){
                            printf(RED("A coluna %d já possui o valor %d."), erroC + 1, numero);
                        }
                        else{
                            printf(RED("A região %d já possui o valor %d"), regiao, numero);
                        }
                    }
                                                   
                }else{
                    printf(RED("Jogada inválida! Lembre-se que as regiões e os números variam de 1 a 9, e as linhas e colunas de 1 a 3.\n"));
                    sleep(1);
                }
            }
            else{
                printf(RED("A jogada deve ser descrita no formato <RLCN>!\nPor exemplo, comando 4127 insere o número “7” na linha “1”, coluna “2” da região “4”.\n"));
                sleep(3);
            }   
        }
        copiaMatriz = geraCopia(matriz, copiaMatriz);
        if (!sudokuCompleto(matriz) && resolveMatriz(copiaMatriz)){
            printf("\n");
            sleep(1);
            system("clear");
            imprimirMatriz(matriz);
            printf("\nDigite a celula ou o comando a alterar: ");
            scanf("%s", comando);
            tamanhoComando = strlen(comando);
        }
        printf("\n");
        system("clear");
        imprimirMatriz(matriz);
        printf("\n");
        copiaMatriz = geraCopia(matriz, copiaMatriz);
    }

    if(!resolveMatriz(copiaMatriz)){
        printf(RED("\tVocê perdeu!\nO sudoku não apresenta mais soluções.\n"));
        sleep(3);
    }
    else if(sudokuCompleto(matriz)){
        printf(CYAN("\tParabéns!\nVocê venceu o SUDOKU !!!\n"));
        sleep(3);
    }
    else if(verificaJogoSalvo(nomeArq, matriz) == 0){
        printf("Digite o nome do arquivo: ");
        scanf("%s", nomeArq);
        salvarJogo(matriz, nomeArq);
    }

    liberaMemoriaMatriz(copiaMatriz);
}
