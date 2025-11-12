#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h> // Para usar bool

// a) Estrutura Carro (Seu código está perfeito)
typedef struct Carro
{
    char modelo[100];
    int ano;
    float preco;
} Carro;

// b) Construtor newCarro (Seu código está perfeito)
Carro *newCarro(const char *modelo, int ano, float preco)
{
    Carro *car = (Carro *)malloc(sizeof(Carro));
    strncpy(car->modelo, modelo, sizeof(car->modelo) - 1);
    car->modelo[sizeof(car->modelo) - 1] = '\0';
    car->ano = ano;
    car->preco = preco;
    return car;
}

// c) Função printCarro (Seu código está perfeito, adicionei \n)
void printCarro(Carro *p)
{
    printf(" [%d] %s - R$ %.2f\n", p->ano, p->modelo, p->preco);
}

// --- PARTE D (QuickSort) ---

// (CORREÇÃO 2: Lógica de 'particao' corrigida)
// PARTE D (QuickSort): O "Trabalhador" (Particionamento)
int particao(Carro* vetor[], int p, int r, int opcao) {
    
    // 1. O Pivô é um PONTEIRO para Carro
    Carro* pivo_Carro = vetor[p];
    
    int topo = p; 
    Carro* temp; // Variável de troca

    // 2. O laço 'i' vasculha
    for (int i = p + 1; i <= r; i++) {
        
        bool eh_menor = false; // Flag para a decisão
        
        // 3. A COMPARAÇÃO (Corrigida para Carro)
        if (opcao == 1) { // 1 = Ano (crescente)
            if (vetor[i]->ano < pivo_Carro->ano) {
                eh_menor = true;
            }
        } else if (opcao == 2) { // 2 = Preco (decrescente)
            // (Note o sinal > para ordem DECRESCENTE)
            if (vetor[i]->preco > pivo_Carro->preco) {
                eh_menor = true; 
            }
        } else if (opcao == 3) { // 3 = Modelo (alfabético)
            if (strcmp(vetor[i]->modelo, pivo_Carro->modelo) < 0) {
                eh_menor = true;
            }
        }

        // 4. A TROCA (Sua lógica de swap está correta)
        if (eh_menor) {
            topo++;
            temp = vetor[i];
            vetor[i] = vetor[topo];
            vetor[topo] = temp;
        }
    }

    // 5. POSICIONAMENTO FINAL DO PIVÔ
    temp = vetor[p];
    vetor[p] = vetor[topo];
    vetor[topo] = temp;

    return topo; // Retorna a posição final do pivô
}


// (CORREÇÃO 1: A função "Gerente" que estava faltando)
// PARTE D (QuickSort): O "Gerente" (Recursivo)
void ordenaPorQuickSort(Carro* vetor[], int p, int r, int opcao) {
    // Caso Base: [cite: 3668-3669]
    if (p < r) {
        // 1. Dividir
        int q = particao(vetor, p, r, opcao);
        
        // 2. Conquistar [cite: 3669-3670]
        ordenaPorQuickSort(vetor, p, q - 1, opcao); // Esquerda
        ordenaPorQuickSort(vetor, q + 1, r, opcao); // Direita
    }
}


// PARTE E: Sua função 'main' (Corrigida para chamar a função certa)
int main()
{
    int n = 6;
    Carro *vetor_carros[n]; 
    int opcao, i;

    // Preenchimento (Seu código estava perfeito)
    vetor_carros[0] = newCarro("Modelo Y", 2022, 150000.00);
    vetor_carros[1] = newCarro("Kwid", 2021, 55000.00);
    vetor_carros[2] = newCarro("Civic", 2022, 160000.00);
    vetor_carros[3] = newCarro("Hilux", 2019, 210000.00);
    vetor_carros[4] = newCarro("Onix", 2020, 70000.00);
    vetor_carros[5] = newCarro("Fusca", 1975, 15000.00);

    // Impressão Original (Seu código estava perfeito)
    printf("--- Garagem Original ---\n");
    for (i = 0; i < n; i++)
    {
        printCarro(vetor_carros[i]);
    }
    printf("\n");

    // Menu (Seu código estava perfeito)
    printf("Ordenar por:\n");
    printf("  1 - Ano (crescente)\n");
    printf("  2 - Preco (decrescente)\n");
    printf("  3 - Modelo (alfabetico)\n");
    printf("Opcao: ");
    scanf("%d", &opcao);

    // 5. Chame a função de ordenação QuickSort (CORRIGIDO)
    // (Lembre-se: QuickSort recebe p=início e r=fim [cite: 3668-3669])
    ordenaPorQuickSort(vetor_carros, 0, n - 1, opcao);

    // 6. Imprima a lista ordenada (Seu código estava perfeito)
    printf("\n--- Garagem Ordenada ---\n");
    for (i = 0; i < n; i++)
    {
        printCarro(vetor_carros[i]);
    }

    // 7. Libere toda a memória alocada (Seu código estava perfeito)
    printf("\nLiberando memoria...\n");
    for (i = 0; i < n; i++)
    {
        free(vetor_carros[i]);
    }

    return 0;
}