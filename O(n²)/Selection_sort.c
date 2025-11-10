void selectionSort(int *V, int N){
    int i, j, menor, troca;
    
    // 1. O LAÇO DE FORA (A "PAREDE")
    // Vai de 0 até o PENÚLTIMO elemento. Quando i for n-2,
    // o último elemento (n-1) já estará correto.
    for(i = 0; i < N-1; i++){
        
        // 2. A SUPOSTA POSIÇÃO DO MENOR
        // Assume que o menor elemento é o primeiro da parte "bagunçada".
        menor = i;
        
        // 3. O LAÇO DE DENTRO (A "BUSCA")
        // O 'j' vasculha o resto do vetor (de i+1 até o fim)
        // procurando pelo verdadeiro menor elemento.
        for(j = i+1; j < N; j++){
            
            // 4. A COMPARAÇÃO
            // Se encontrar um elemento (V[j]) menor que o 'menor' atual...
            if(V[j] < V[menor])
                // ...atualiza o ÍNDICE do menor.
                menor = j;
        }
        
        // 5. A TROCA (SWAP)
        // Se o índice 'i' for diferente do 'menor' (ou seja, se encontramos
        // um menor em outra posição), realiza a troca.
        if(i != menor){
            troca = V[i];
            V[i] = V[menor];
            V[menor] = troca;
        }
    }
}