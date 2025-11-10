/*Exercício de Implementação: Insertion Sort em Estruturas
Enunciado: Implemente as seguintes funcionalidades em C:

a) Estrutura Livro: Crie uma estrutura Livro contendo:

char titulo[100]

char autor[100]

int ano_publicacao

b) Construtor newLivro: Faça um construtor que aloque dinamicamente um Livro, receba os valores para titulo, autor e ano_publicacao, e retorne um ponteiro para a estrutura criada.

c) Função printLivro: Faça uma função que receba um ponteiro para Livro e imprima seus dados em uma única linha formatada (ex: [Ano: 1997] "Harry Potter" (J.K. Rowling)).

d) Função ordenaPorInsercao (Insertion Sort): Implemente a função void ordenaPorInsercao(Livro* vetor[], int n, int opcao). Esta função deve ordenar o vetor de ponteiros para Livro usando o algoritmo de inserção iterativo (similar ao insercaoIte da apostila ). A função deve suportar dois critérios de ordenação:

opcao == 1: Ordenar por titulo (em ordem alfabética crescente).

opcao == 2: Ordenar por ano_publicacao (em ordem crescente, do mais antigo para o mais novo).

e) Função main: Na função main:

Crie um vetor de 5 ponteiros para Livro.

Preencha este vetor criando 5 livros diferentes usando seu construtor newLivro.

Imprima a lista original de livros.

Peça ao usuário para digitar a opcao de ordenação (1 para Título, 2 para Ano).

Chame a função ordenaPorInsercao para ordenar o vetor.

Imprima a lista de livros já ordenada.

Libere toda a memória alocada dinamicamente (free) no final.

Dicas para a Parte (d):

A sua função ordenaPorInsercao vai ter um laço for externo (de i = 1 até n-1, ou N=2 até n como na apostila).

Dentro dele, você deve "pegar" a "nova carta" (o ponteiro) para inserir: Livro* chave = vetor[i];.

O laço interno (while ou for com j) vai "abrir espaço" no vetor.

A comparação dentro do laço while é a parte crucial. Ela deve verificar a opcao:

opcao == 1: strcmp(vetor[j-1]->titulo, chave->titulo) > 0

opcao == 2: vetor[j-1]->ano_publicacao > chave->ano_publicacao

O "empurrão" (vetor[j] = vetor[j-1];) move os ponteiros para a direita.

No final, você encaixa a chave (o ponteiro) no lugar certo: vetor[j] = chave;.*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Livro
{
    char titulo[100];
    char autor[100];
    int ano_publicacao;
} Livro;

Livro *newLivro(const char *titulo, const char *autor, int ano_publicacao)
{
    Livro *libro = (Livro *)malloc(sizeof(Livro));

    strncpy(libro->titulo, titulo, sizeof(libro->titulo) - 1);
    libro->titulo[sizeof(libro->titulo) - 1] = '\0';

    strncpy(libro->autor, autor, sizeof(libro->autor) - 1);
    libro->autor[sizeof(libro->autor) - 1] = '\0';

    libro->ano_publicacao = ano_publicacao;

    return libro;
}

void printLivro(Livro *L)
{
    printf("[Ano: %d]"
           "%s"
           "(%s)",
           L->ano_publicacao, L->titulo, L->autor);
}

void ordenaPorInsercao(Livro *vetor[], int n, int opcao)
{
    int i, j;
    Livro* chave; // 1. Em vez de 'int aux', usamos 'Livro* chave'

    // Laço 'i' é idêntico: pega a "carta" a partir da segunda
    for (i = 1; i < n; i++)
    {
        // 2. Em vez de 'aux = Vetor[i]', guardamos o PONTEIRO
        chave = vetor[i]; 

        // 3. Agora, escolhemos o laço de "empurrar" baseado na 'opcao'
        if (opcao == 1) // Ordenar por Título
        {
            // Laço 'j' idêntico ao seu, mas com a comparação de string
            for (j = i; (j > 0) && (strcmp(vetor[j - 1]->titulo, chave->titulo) > 0); j--)
            {
                vetor[j] = vetor[j - 1]; // Empurra o ponteiro
            }
            // 4. Encaixa a chave (ponteiro) no buraco
            vetor[j] = chave;
        }
        else if (opcao == 2) // Ordenar por Ano
        {
            // Laço 'j' idêntico ao seu, mas com a comparação de ano
            for (j = i; (j > 0) && (vetor[j - 1]->ano_publicacao > chave->ano_publicacao); j--)
            {
                vetor[j] = vetor[j - 1]; // Empurra o ponteiro
            }
            // 4. Encaixa a chave (ponteiro) no buraco
            vetor[j] = chave;
        }
    }
}



int main(){
     Livro *vetor[5];
    int opcao, i;

    // Preenchendo o vetor com 5 livros diferentes
    vetor[0] = newLivro("Harry Potter", "J.K. Rowling", 1997);
    vetor[1] = newLivro("O Senhor dos Aneis", "J.R.R. Tolkien", 1954);
    vetor[2] = newLivro("Dom Casmurro", "Machado de Assis", 1899);
    vetor[3] = newLivro("1984", "George Orwell", 1949);
    vetor[4] = newLivro("O Pequeno Principe", "Antoine de Saint-Exupery", 1943);

    printf("Lista original de livros:\n");
    for (i = 0; i < 5; i++)
    {
        printLivro(vetor[i]);
        printf("\n");
    }

    printf("\nDigite a opcao de ordenacao (1 para Titulo, 2 para Ano): ");
    scanf("%d", &opcao);

    ordenaPorInsercao(vetor, 5, opcao);

    printf("\nLista de livros ordenada:\n");
    for (i = 0; i < 5; i++)
    {
        printLivro(vetor[i]);
        printf("\n");
    }

    // Liberando a memoria alocada
    for (i = 0; i < 5; i++)
    {
        free(vetor[i]);
    }

    return 0;

}