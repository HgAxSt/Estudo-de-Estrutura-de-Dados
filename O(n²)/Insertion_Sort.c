
void insertionSort(int *Vetor, int N)
{
    int i, j, aux;
    for (i = 1; i < N; i++)
    {
        // 1. Pega a "nova carta"
        aux = Vetor[i];

        // 2. O laço 'j' agora SÓ EMPURRA as cartas maiores para a direita
        for (j = i; (j > 0) && (aux < Vetor[j - 1]); j--)
        {
            Vetor[j] = Vetor[j - 1];
            // A LINHA "Vetor[j] = aux;" FOI REMOVIDA DAQUI.
        }

        // 3. DEPOIS que o laço 'j' terminou, 'j' está no "buraco" certo.
        //    Agora sim, encaixa a nova carta.
        Vetor[j] = aux;
    }
}