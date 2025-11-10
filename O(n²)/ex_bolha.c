/*Exercício de Implementação: Bubble Sort
Enunciado: Implemente as seguintes funcionalidades em C:

a) Estrutura Produto: Crie uma estrutura Produto contendo:

char nome[100]

int codigo

float preco

b) Construtor newProduto: Faça um construtor que aloque dinamicamente um Produto, receba os valores para nome, codigo e preco, e retorne um ponteiro para a estrutura criada.

c) Função printProduto: Faça uma função que receba um ponteiro para Produto e imprima seus dados em uma única linha formatada (ex: [Codigo: 101, Nome: Arroz, Preco: R$ 25.50]).

d) Função ordenaPorBolha (Bubble Sort): Implemente a função void ordenaPorBolha(Produto* vetor[], int n, int opcao). Esta função deve ordenar o vetor de ponteiros para Produto usando o algoritmo da bolha iterativo . A função deve suportar dois critérios de ordenação baseados no parâmetro opcao:

opcao == 1: Ordenar por codigo (em ordem crescente).

opcao == 2: Ordenar por preco (em ordem decrescente, do mais caro para o mais barato).

e) Função main: Na função main:

Crie um vetor de 5 ponteiros para Produto.

Preencha este vetor criando 5 produtos diferentes usando seu construtor newProduto.

Imprima a lista original de produtos.

Peça ao usuário para digitar a opcao de ordenação (1 para Código, 2 para Preço).

Chame a função ordenaPorBolha para ordenar o vetor.

Imprima a lista de produtos já ordenada.

Libere toda a memória alocada dinamicamente (free) no final.*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Produto
{
    char nome[100];
    int codigo;
    float preco;
} Produto;

Produto *newProduto(const char *nome, int codigo, float preco)
{
    Produto *prod = (Produto *)malloc(sizeof(Produto));
    strncpy(prod->nome, nome, sizeof(prod->nome) - 1);
    prod->nome[sizeof(prod->nome) - 1] = '\0';
    prod->codigo = codigo;
    prod->preco = preco;
    return prod;
}

void printProduto(Produto *p)
{
    printf("NOME: %s | CODIGO: %d | PRECO: %.2f\n", p->nome, p->codigo, p->preco);
}

void ordenaPorBolha(Produto *vetor[], int n, int opcao)
{
    int i, continua, fim = n;

    // 1. A variável de troca DEVE ser um ponteiro para Produto
    Produto *temp;

    do
    {
        continua = 0; // Flag para 'nenhuma troca'

        for (i = 0; i < fim - 1; i++)
        {
            bool deve_trocar = false; // Flag para organizar a lógica

            // 2. A COMPARAÇÃO agora usa a 'opcao' e acessa os campos com '->'
            if (opcao == 1)
            { // Por código, crescente
                if (vetor[i]->codigo > vetor[i + 1]->codigo)
                {
                    deve_trocar = true;
                }
            }
            else if (opcao == 2)
            { // Por preço, decrescente
                if (vetor[i]->preco < vetor[i + 1]->preco)
                {
                    deve_trocar = true;
                }
            }

            // 3. A TROCA agora move os ponteiros
            if (deve_trocar)
            {
                temp = vetor[i];
                vetor[i] = vetor[i + 1];
                vetor[i + 1] = temp;

                continua = 1; // Marca que uma troca ocorreu
            }
        }
        fim--;
    } while (continua != 0); // (Corrigindo o bug do 'continua = i')
}

int main()
{
    Produto *vetor[5];
    int opcao, i;

    // Preenchendo o vetor com 5 produtos diferentes
    vetor[0] = newProduto("Arroz", 101, 25.50);
    vetor[1] = newProduto("Feijao", 102, 15.30);
    vetor[2] = newProduto("Macarrao", 103, 8.90);
    vetor[3] = newProduto("Azeite", 104, 32.00);
    vetor[4] = newProduto("Cafe", 105, 18.75);

    printf("Lista original de produtos:\n");
    for (i = 0; i < 5; i++)
    {
        printProduto(vetor[i]);
    }

    printf("\nDigite a opcao de ordenacao (1 para Codigo, 2 para Preco): ");
    scanf("%d", &opcao);

    ordenaPorBolha(vetor, 5, opcao);

    printf("\nLista de produtos ordenada:\n");
    for (i = 0; i < 5; i++)
    {
        printProduto(vetor[i]);
    }

    // Liberando a memoria alocada
    for (i = 0; i < 5; i++)
    {
        free(vetor[i]);
    }

    return 0;
}