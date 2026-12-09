#include "myLib.cpp"

float trovaMax(float *prezzi, int n)
{
    float prezzoMax = prezzi[0];

    for (int i = 0; i < n; i++)
    {
        if (prezzoMax < prezzi[i])
        {
            prezzoMax = prezzi[i];
        }
    }

    return prezzoMax;
}

int main()
{
    FILE *fp = fopen("prodotti.txt", "r");

    if (fp == NULL)
    {
        printf("ERRORE!");
    }
    else
    {
        int n_prodotti;
        fscanf(fp, "%d", &n_prodotti);

        char **codice = (char **)malloc((size_t)n_prodotti * sizeof(char *));
        char **nome = (char **)malloc((size_t)n_prodotti * sizeof(char *));

        int *quantita = (int *)malloc((size_t)n_prodotti * sizeof(int));
        float *prezzo = (float *)malloc((size_t)n_prodotti * sizeof(float));

        for (int i = 0; i < n_prodotti; i++)
        {
            // OCCHIO AD ALLOCARE QUESTO SPAZIO
            codice[i] = (char *)malloc((size_t)MAX_str * sizeof(char));
            nome[i] = (char *)malloc((size_t)MAX_str * sizeof(char));

            fscanf(fp, "%s %s %d %f", codice[i], nome[i], &quantita[i], &prezzo[i]);
        }

        float prezzoTot = 0.0;

        for (int i = 0; i < n_prodotti; i++)
        {
            prezzoTot += prezzo[i] * quantita[i];

            printf("\nCodice: %s", codice[i]);
            printf("\nNome: %s", nome[i]);
            printf("\nQuantita: %d", quantita[i]);
            printf("\nPrezzo: %.2f", prezzo[i]);
        }

        printf("\nPrezzo Totale: %.2f", prezzoTot);

        float prezzoMax = trovaMax(prezzo, n_prodotti);

        for (int i = 0; i < n_prodotti; i++)
        {
            if (prezzo[i] == prezzoMax)
            {
                printf("\nCodice: %s", codice[i]);
                printf("Nome: %s\n", nome[i]);
                printf("Prezzo: %.2f\n", prezzo[i]);
            }
        }

        printf("Inserisci il Codice di un Prodotto: ");
        char *codiceInserito = strLeggi(); // OCCHIO A COME VIENE INIZIALIZZATA LA STRINGA
        strClean(codiceInserito);

        int pos = -1;
        for (int i = 0; i < n_prodotti; i++)
        {
            if (strcmp(codiceInserito, codice[i]) == 0)
            {
                pos = i;
            }
        }

        if (pos != -1)
        {
            printf("\nCodice: %s", codice[pos]);
            printf("Nome: %s\n", nome[pos]);
            printf("Quantita: %d\n", quantita[pos]);
            printf("Prezzo: %.2f\n", prezzo[pos]);
        }
        else
        {
            printf("Prodotto non trovato in archivio.");
        }

        free(codiceInserito);

        FILE *fp2 = fopen("riordino.txt", "w");

        int count = 0;
        for (int i = 0; i < n_prodotti; i++)
        {
            if (quantita[i] < 5)
            {
                fprintf(fp2, "Codice: %s\n", codice[i]);
                fprintf(fp2, "Nome: %s\n", nome[i]);
                fprintf(fp2, "Quantita: %d\n", quantita[i]);
                fprintf(fp2, "Prezzo %.2f\n", prezzo[i]);
                fprintf(fp2, "--------------------------------\n");
                count++;
            }
        }
        fprintf(fp2, "Il Numero di Prodotti da Riordinare è: %d", count);

        fclose(fp2);
        fclose(fp);

        for (int i = 0; i < n_prodotti; i++)
        {
            free(codice[i]);
            free(nome[i]);
        }

        free(codice);
        free(nome);
        free(quantita);
        free(prezzo);
    }
}