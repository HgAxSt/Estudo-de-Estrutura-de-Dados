#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h> // Para usar bool

// a) Estrutura Carro
typedef struct Carro
{
    char modelo[100];
    int ano;
    float preco;
} Carro;

// b) Construtor newCarro
Carro *newCarro(const char *modelo, int ano, float preco)
{
    Carro *car = (Carro *)malloc(sizeof(Carro));
    strncpy(car->modelo, modelo, sizeof(car->modelo) - 1);
    car->modelo[sizeof(car->modelo) - 1] = '\0';
    car->ano = ano;
    car->preco = preco;
    return car;
}

// c) Função printCarro (com \n adicionado para melhor formatação)
void printCarro(Carro *p)
{
    printf(" [%d] %s - R$ %.2f\n", p->ano, p->modelo, p->preco);
}

// --- FUNÇÃO Merge CORRIGIDA ---
/**
 * 4.1) Função "Trabalhador" (merge / intercalação)
 * Pega dois vetores (v1, v2) de PONTEIROS que já estão ordenados
 * e os combina em um vetor maior (v), de forma ordenada.
 */
void Merge(Carro *vetor1[], int n1, Carro *vetor2[], int n2, Carro *vetor[], int opcao)
{
    int top1 = 0, top2 = 0, top = 0;

    // Laço principal que costura os dois vetores:
    while (top1 < n1 && top2 < n2)
    {
        bool v1_vem_primeiro = false;

        if (opcao == 1) // ano crescente
        {
            if (vetor1[top1]->ano <= vetor2[top2]->ano)
            {
                v1_vem_primeiro = true;
            }
        }
        else if (opcao == 2) // preço decrescente
        {
            // CORREÇÃO 1: Atribui 'true' em vez de só chamar a variável
            if (vetor1[top1]->preco >= vetor2[top2]->preco)
            {
                v1_vem_primeiro = true; 
            }
        }
        else if (opcao == 3) // Modelo (alfabético)
        {
            if (strcmp(vetor1[top1]->modelo, vetor2[top2]->modelo) <= 0)
            {
                v1_vem_primeiro = true;
            }
        }

        // CORREÇÃO 2: Usa os índices corretos (top1 e top2)
        if (v1_vem_primeiro)
        {
            vetor[top++] = vetor1[top1++];
        }
        else
        {
            vetor[top++] = vetor2[top2++];
        }
        
        // CORREÇÃO 3: Os laços restantes são movidos para FORA do while principal
    }

    // --- CORREÇÃO 3 (continuação) ---
    // Estes laços só executam APÓS o laço principal terminar

    // Copia o que sobrou de v1
    while (top1 < n1)
    {
        vetor[top++] = vetor1[top1++];
    }

    // Copia o que sobrou de v2
    while (top2 < n2)
    {
        vetor[top++] = vetor2[top2++];
    }
}

// função gerente recursiva geral que quebra o vetor ao meio
// (O seu código aqui já estava perfeito)
void MergeSortCarros(Carro *vetor[], int n, int opcao)
{
    // caso base: se o vetor tem 1 elemento ou menos, já está ordenado
    if (n <= 1)
    {
        return;
    }

    // agora vamos o dividir o vetor ao meio:
    int n1 = n / 2;
    int n2 = n - n1;

    //agora, alocamos a memória:
    Carro **v1 = (Carro **)malloc(sizeof(Carro *) * n1);
    Carro **v2 = (Carro **)malloc(sizeof(Carro *) * n2);

    for (int i = 0; i < n1; i++)
    {
        v1[i] = vetor[i];
    }

    for (int i = 0; i < n2; i++)
    {
        v2[i] = vetor[n1 + i];
    }
    //chama para dividir e ordenar
    MergeSortCarros(v1, n1, opcao);
    MergeSortCarros(v2, n2, opcao);
    //chama para juntar as metades ordenadas
    Merge(v1, n1, v2, n2, vetor, opcao);

    free(v1);
    free(v2);
}

// Sua função main (perfeita, apenas removi os \n dos prints)
int main()
{
    int n = 6;
    Carro *vetor_carros[n]; // 1. Crie um vetor de 6 ponteiros
    int opcao, i;

    // 2. Preencha o vetor
    vetor_carros[0] = newCarro("Modelo Y", 2022, 150000.00);
    vetor_carros[1] = newCarro("Kwid", 2021, 55000.00);
    vetor_carros[2] = newCarro("Civic", 2022, 160000.00);
    vetor_carros[3] = newCarro("Hilux", 2019, 210000.00);
    vetor_carros[4] = newCarro("Onix", 2020, 70000.00);
    vetor_carros[5] = newCarro("Fusca", 1975, 15000.00);

    // 3. Imprima a lista original
    printf("--- Garagem Original ---\n");
    for (i = 0; i < n; i++)
    {
        printCarro(vetor_carros[i]);
    }
    printf("\n");

    // 4. Peça ao usuário a opcao
    printf("Ordenar por:\n");
    printf("  1 - Ano (crescente)\n");
    printf("  2 - Preco (decrescente)\n");
    printf("  3 - Modelo (alfabetico)\n");
    printf("Opcao: ");
    scanf("%d", &opcao);

    // 5. Chame a função de ordenação MergeSort
    MergeSortCarros(vetor_carros, n, opcao);

    // 6. Imprima a lista ordenada
    printf("\n--- Garagem Ordenada ---\n");
    for (i = 0; i < n; i++)
    {
        printCarro(vetor_carros[i]);
    }

    // 7. Libere toda a memória alocada
    printf("\nLiberando memoria...\n");
    for (i = 0; i < n; i++)
    {
        free(vetor_carros[i]); // Libera cada 'Carro' criado com newCarro
    }

    return 0;
}