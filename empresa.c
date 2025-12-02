#include "empresa.h"
#include <stdio.h>
#include <string.h>

// Definições e variáveis globais
#define MAX_FUNCIONARIOS 15
const char DATA_FILE[] = "empresa_dados.csv";
Funcionario empresa[MAX_FUNCIONARIOS];
int qtde = 0;
int vazia = 1;


int carrega_dados() {
    FILE* file = fopen(DATA_FILE, "r");
    if (file != NULL) {
        printf("Carregando dados do arquivo...\n");
        int i = 0;
        while (i < MAX_FUNCIONARIOS && fscanf(file, "%49[^,],%8[^,],%49[^,],%f\n", empresa[i].nome, empresa[i].matricula, empresa[i].cargo, &empresa[i].salario) == 4) {
            i++;
        }
        qtde = i;
        vazia = (qtde == 0) ? 1 : 0;
        fclose(file);
        return 0;
    }
    
    printf("Arquivo de dados nao encontrado.\n");
    return -1;
}

int salva_dados() {
    FILE* file = fopen(DATA_FILE, "w");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo para escrita.\n");
        return -1;
    }
    for (int i = 0; i < qtde; i++) {
        fprintf(file, "%s,%s,%s,%.2f\n", empresa[i].nome, empresa[i].matricula, empresa[i].cargo, empresa[i].salario);
    }
    fclose(file);
    return 0;
}



Funcionario cria_funcionario() {
        Funcionario func;
        printf("Digite o nome do Funcionario: ");
        scanf("%49s", func.nome);
        printf("Digite a matricula do Funcionario: ");
        scanf("%8s", func.matricula);
        printf("Digite o cargo do Funcionario: ");
        scanf("%49s", func.cargo);
        printf("Digite o salario do Funcionario: ");
        scanf("%f", &func.salario);
        return func;
}

int adiciona_funcionario() {

    if (qtde < MAX_FUNCIONARIOS) {
        Funcionario func = cria_funcionario();

        if (vazia) {
            printf("Adicionando o primeiro funcionario com sucesso!\n");
            empresa[0] = func;
            qtde++;
            vazia = 0;
            return 0;
        }

        for(int i = 0; i < qtde; i++) {
            //Checa se o funcionario ja existe
            if(strcmp(empresa[i].matricula, func.matricula) == 0) {
                printf("Funcionario com essa matricula ja existe!\n");
                return -1;
            }

            //Insere em ordem alfabetica pela matricula
            if (strcmp(empresa[i].matricula, func.matricula) > 0) {
                // Desloca os elementos para a direita
                for (int j = qtde; j > i; j--) {
                    empresa[j] = empresa[j - 1];
                }

                printf("Inserindo funcionario na posicao %d.\n", i);
                empresa[i] = func;
                qtde++;
                vazia = 0;
                return 0;
            }
        }

        // Se não encontrou espaço na ordem, adiciona no final
        printf("Adicionando funcionario no final da lista.\n");
        empresa[qtde] = func;
        qtde++;
        vazia = 0;
        return 0;
    }

    printf("Nao foi possivel adicionar funcionario! Vetor cheio!\n");
    return -1;
}

int busca_funcionario(char matricula[9]) {
    for (int i = 0; i < qtde; i++) {
        if (strcmp(empresa[i].matricula, matricula) == 0) {
            return i;
        }
    }
    printf("Funcionario nao encontrado!\n");
    return -1;
}

int remove_funcionario(char matricula[9]) {
    int indice = busca_funcionario(matricula);

    if (indice != -1) {
        for (int i = indice; i < qtde - 1; i++) {
            empresa[i] = empresa[i + 1];
        }
        qtde--;
        if (qtde == 0) {
            vazia = 1;
        }
        printf("Funcionario removido com sucesso!\n");
        return 0;
    }
    return -1;
}

void imprime_funcionario(char matricula[9]) {
    int indice = busca_funcionario(matricula);
    if(indice == -1) {
        printf("Funcionario nao encontrado!\n");
        return;
    }
    printf("Nome: %s\n", empresa[indice].nome);
    printf("Matricula: %s\n", empresa[indice].matricula);
    printf("Cargo: %s\n", empresa[indice].cargo);
    printf("Salario: %.2f\n", empresa[indice].salario);
}

void imprime_empresa() {
    if (vazia) {
        printf("Nao ha funcionarios registrados!\n");
        return;
    }
    for (int i = 0; i < qtde; i++) {
        printf("Funcionario %d:\n", i + 1);
        imprime_funcionario(empresa[i].matricula);
        printf("--------------------------\n");
    }
}

void deleta_empresa() {
    if( vazia ) {
        printf("Nao existe funcionarios cadastrados!\n");
    } else {
        vazia = 1;
        qtde = 0;
        printf("Todos os funcionarios foram deletados!\n");
    }
}

void mostra_menu() {
    printf("\n--------------- M E N U ---------------\n");
    printf("---------------------------------------\n\n");
    printf("     1 - Adicionar Funcionario\n");
    printf("     2 - Remover Funcionario \n");
    printf("     3 - Buscar Funcionario \n");
    printf("     4 - Imprimir Lista de Funcionarios\n");
    printf("     5 - Deletar Todos os Funcionarios\n");
    printf("     6 - Salvar e Sair\n");
    printf("---------------------------------------\n\n");
}