void Selection(int *Vetor, int N)
{
    int i, j, menor, troca;

    for (i = 0; i < N - 1; i++)
    {
        menor = i;

        for (j = i + 1; j < N; j++)
        {
            if (Vetor[j] < Vetor[menor])
            {
                menor = j;
            }
        }
        if (i != menor)
        {

            troca = Vetor[i];
            Vetor[i] = Vetor[menor];
            Vetor[menor] = troca;
        }
    }
}