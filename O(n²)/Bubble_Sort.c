void bubbleSort(int *V, int N)
{
    int i, continua, aux, fim = N;
    do
    { 
        continua = 0; // 0 significa "nenhuma troca ocorreu nesta passagem"
        
        for (i = 0; i < fim - 1; i++)
        {
            if (V[i] > V[i + 1])
            {
                aux = V[i];
                V[i] = V[i + 1];
                V[i + 1] = aux;
                
                // Correção aqui:
                continua = 1; // 1 significa "uma troca ocorreu"
            }
        }
        fim--;
        
    } while (continua != 0); // O loop continua SE (continua == 1)
}