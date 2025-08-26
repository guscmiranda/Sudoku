// Gustavo Costa Miranda 22.2.4061

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "matriz.h"
#include "valida.h"
#include "menu.h"
#include "arquivos.h"
#include "comandos.h"

#include "formatacao.h"

int main(){
    int **matriz;
    matriz = declaraMatriz();
    //Imprime as opcoes do menu, e permite com que o usuario escolha uma delas
    printMenu();

    //Coloca em prática o funcionamento das opções do menu principal
    opcoesMenu (matriz);
    
    liberaMemoriaMatriz(matriz);
    
    return 0;
}

