#ifndef EMPRESA_H
#define EMPRESA_H


struct funcionario {
    char nome[50];
    char matricula[9];
    char cargo[50];
    float salario;
};

typedef struct funcionario Funcionario;

// Funções relacionadas a persistência de dados
int carrega_dados();
int salva_dados();


// Funções relacionadas à manipulação dos funcionários
//Cria a estrutura da empresa (não implementada neste exercício)
// Funcionario* cria_empresa();

// Cria um funcionário (retorna struct preenchida)
Funcionario cria_funcionario();
// Adiciona o funcionário criado ao vetor da empresa
int adiciona_funcionario();
int remove_funcionario(char matricula[9]);
int busca_funcionario(char matricula[9]);
void imprime_funcionario(char matricula[9]);

void imprime_empresa();
void deleta_empresa();
void mostra_menu();

#endif // EMPRESA_H