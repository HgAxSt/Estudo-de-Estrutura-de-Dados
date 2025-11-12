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

void ordenaBubble(Aluno *vetor[], int n, int opcao)
{
    int i, continua, fim = n;
    Aluno *aux;
    do
    {
        continua = 0;
        for (i = 0; i < fim - 1; i++)
        {
            bool deve_trocar = false;

            if (opcao == 1)
            {
                if (strcmp(vetor[i]->nome, vetor[i + 1]->nome) > 0)
                {
                    deve_trocar = true;
                }
            }
            else if (opcao == 2)
            {
                if (vetor[i]->RA > vetor[i + 1]->RA)
                {
                    deve_trocar = true;
                }
            }

            else if (opcao == 3)
            {
                if (vetor[i]->CR > vetor[i + 1]->CR)
                {
                    deve_trocar = true;
                }
            }
            if (deve_trocar)
            {
                aux = vetor[i];
                vetor[i] = vetor[i + 1];
                vetor[i + 1] = aux;
                continua = 1;
            }
        }
        fim--;
    } while (continua != 0);
}

int main() {
    // 1. Cria e preenche o vetor de 5 ponteiros para Aluno
    Aluno* vetor_alunos[5];
    vetor_alunos[0] = newAluno("Bruno Costa", 11223, 7.2);
    vetor_alunos[1] = newAluno("Ana Silva", 12345, 8.5);
    vetor_alunos[2] = newAluno("Carla Dias", 15678, 9.1);
    vetor_alunos[3] = newAluno("Daniel Faria", 13000, 6.8);
    vetor_alunos[4] = newAluno("Ana Zelia", 10001, 8.9);

    // Imprime a lista original
    printf("--- VETOR ORIGINAL ---\n");
    for (int i = 0; i < 5; i++) {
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
    ordenaBubble(vetor_alunos, 5, opcao_usuario);

    // 4. Imprime o resultado ordenado
    printf("\n--- VETOR ORDENADO ---\n");
    for (int i = 0; i < 5; i++) {
        printAluno(vetor_alunos[i]);
    }

    // 5. Libera a memória (boa prática!)
    for (int i = 0; i < 5; i++) {
        free(vetor_alunos[i]);
    }

    return 0;
}