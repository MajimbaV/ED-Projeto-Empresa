
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "empresa.h"

int main(void){

    carrega_dados();
    system("pause");
    int running = 1;
    while (running)
    {
        system("cls");
        mostra_menu();
        int prompt;
        scanf("%d", &prompt);

        switch (prompt)
        {
        case 1:
            system("cls");
            adiciona_funcionario();
            system("pause");
            break;
        
        case 2:
            system("cls");
            char matricula[10];
            printf("Informe a matricula do funcionario: ");
            scanf("%9s", matricula);
            remove_funcionario(matricula);

            system("pause");
            break;

        case 3:
            system("cls");
            printf("Informe a matricula do funcionario: ");
            char matriculaBusca[10];
            scanf("%9s", matriculaBusca);
            imprime_funcionario(matriculaBusca);

            system("pause");
            break;

        case 4:
            system("cls");
            printf("\n------------------------\n");
            printf("Lista de Funcionarios: \n");
            imprime_empresa();

            system("pause");
            break;
    
        case 5:
            system("cls");
            deleta_empresa();
            system("pause");
            break;

        case 6:
            system("cls");
            printf("Encerrando programa...\n");
            running = 0;
            break;

        default:
            printf("Operação Inválida! Tente novamente\n");
            getchar();
            break;
        }
        
    }
    salva_dados();
    printf("Pressione enter para sair...");
    getchar();
    getchar();

    return 0;
}