#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Aluno
{
    char nome[100];
    int RA;
    float CR;
} Aluno;

Aluno *newAluno(const char *nome, int RA, float CR)
{
    Aluno *a = (Aluno *)malloc(sizeof(Aluno));
    strncpy(a->nome, nome, sizeof(a->nome) - 1);
    a->nome[sizeof(a->nome) - 1] = '\0';
    a->CR = CR;
    a->RA = RA;

    return a;
}

void printAluno(Aluno *p)
{
    printf("NOME:%s | RA:%d | CR:%.2f\n", p->nome, p->RA, p->CR);
}

void ordenaSelection(Aluno *vetor[], int n, int opcao)
{
    int i, j;
    Aluno *chave;

    for (i = 0; i < n - 1; i++)
    {
        // definimos uma suposta posição do menor
        int indice_menor = i;

        for (j = i + 1; j < n; j++)
        {
            bool novo_menor = false;
            if (opcao == 1)
            {
                if (strcmp(vetor[j]->nome, vetor[j + 1]->nome) < 0)
                {
                    novo_menor = true;
                }
            }

            else if (opcao == 2)
            { // Ordenar por RA (crescente)
                if (vetor[j]->RA < vetor[indice_menor]->RA)
                {
                    novo_menor = true;
                }
            }
            else if (opcao == 3)
            {
                if (vetor[j]->CR < vetor[indice_menor]->CR)
                {
                    novo_menor = true;
                }
            }

            if (novo_menor)
            {
                indice_menor = j;
            }
        }
        if (i != indice_menor)
        {
           chave = vetor[i];
            vetor[i] = vetor[indice_menor];
            vetor[indice_menor] =chave;
        }
    }
}

int main()
{
    // 1. Cria e preenche o vetor de 5 ponteiros para Aluno
    Aluno *vetor_alunos[5];
    vetor_alunos[0] = newAluno("Bruno Costa", 11223, 7.2);
    vetor_alunos[1] = newAluno("Ana Silva", 12345, 8.5);
    vetor_alunos[2] = newAluno("Carla Dias", 15678, 9.1);
    vetor_alunos[3] = newAluno("Daniel Faria", 13000, 6.8);
    vetor_alunos[4] = newAluno("Ana Zelia", 10001, 8.9);

    // Imprime a lista original
    printf("--- VETOR ORIGINAL ---\n");
    for (int i = 0; i < 5; i++)
    {
        printAluno(vetor_alunos[i]);
    }
    printf("\n");

    // 2. Pede a opção ao usuário
    int opcao_usuario;
    printf("Ordenar por:\n");
    printf("1 - Nome\n");
    printf("2 - RA\n");
    printf("3 - CR\n");
    printf("Digite a opcao: ");
    scanf("%d", &opcao_usuario);

    // 3. Chama a ordenação
    ordenaSelection(vetor_alunos, 5, opcao_usuario);

    // 4. Imprime o resultado ordenado
    printf("\n--- VETOR ORDENADO ---\n");
    for (int i = 0; i < 5; i++)
    {
        printAluno(vetor_alunos[i]);
    }

    // 5. Libera a memória (boa prática!)
    for (int i = 0; i < 5; i++)
    {
        free(vetor_alunos[i]);
    }

    return 0;
}