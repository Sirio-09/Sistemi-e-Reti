#include "myLib.cpp"

/// @brief Trova il valore massimo tra tre numeri decimali
/// @param scritto Primo valore da confrontare (voto scritto)
/// @param orale Secondo valore da confrontare (voto orale)
/// @param pratico Terzo valore da confrontare (voto pratico)
/// @return Il numero float più alto tra i tre inseriti
float trovaFloatMax(float scritto, float orale, float pratico)
{
    float votoMax;

    if (scritto > orale)
    {
        if (scritto > pratico)
        {
            votoMax = scritto;
        }
        else
        {
            votoMax = pratico;
        }
    }
    else
    {
        if (orale > pratico)
        {
            votoMax = orale;
        }
        else
        {
            votoMax = pratico;
        }
    }

    return votoMax;
}

/// @brief Trova il valore minimo tra tre numeri decimali
/// @param scritto Primo valore da confrontare (voto scritto)
/// @param orale Secondo valore da confrontare (voto orale)
/// @param pratico Terzo valore da confrontare (voto pratico)
/// @return Il numero float più basso tra i tre inseriti
float trovaFloatMin(float scritto, float orale, float pratico)
{
    float votoMin;

    if (scritto < orale)
    {
        if (scritto < pratico)
        {
            votoMin = scritto;
        }
        else
        {
            votoMin = pratico;
        }
    }
    else
    {
        if (orale < pratico)
        {
            votoMin = orale;
        }
        else
        {
            votoMin = pratico;
        }
    }

    return votoMin;
}

/// @brief Cerca il valore massimo all'interno di un vettore di float
/// @param voti Puntatore al vettore di numeri decimali
/// @param n Dimensione del vettore (numero di elementi)
/// @return Il valore più alto presente nel vettore
float trovaMaxInV(float *voti, int n)
{
    float max = voti[0];

    for (int i = 0; i < n; i++)
    {
        if (max < voti[i])
        {
            max = voti[i];
        }
    }

    return max;
}

int main()
{
    // Inserisco il Numero di Studenti
    int n_studenti;
    int isCorrect = 0;
    do
    {
        printf("Inserisci il numero di Studenti: ");
        scanf("%d", &n_studenti);

        if (n_studenti > 0)
        {
            isCorrect = 1;
        }

    } while (isCorrect == 0);


    // Alloco i vettori di nome e cognome che avranno ** essendo la stringa già un puntatore
    char **nome = (char **)malloc((size_t)n_studenti * sizeof(char *));
    char **cognome = (char **)malloc((size_t)n_studenti * sizeof(char *));

    // Alloco i vettori dei voti come float che avranno solo un * non essendo già puntatori
    float *scritto = (float *)malloc((size_t)n_studenti * sizeof(float));
    float *orale = (float *)malloc((size_t)n_studenti * sizeof(float));
    float *pratico = (float *)malloc((size_t)n_studenti * sizeof(float));


    // Vado ad inserire grazie alla strLeggi nome e cognome, rimuovo i caratteri inutili
    // con la strClear e inserisco i voti tramite la scanf
    for (int i = 0; i < n_studenti; i++)
    {
        while (getchar() != '\n');

        printf("\nInserisci il Nome dello Studente: ");
        nome[i] = strLeggi();

        printf("Inserisci il Cognome dello Studente: ");
        cognome[i] = strLeggi();

        strClean(nome[i]);
        strClean(cognome[i]);

        do
        {
            printf("Inserisci il Voto Scritto dello Studente: ");
            scanf("%f", &scritto[i]);
        } while (scritto[i] < 0 || scritto[i] > 10);

        do
        {
            printf("Inserisci il Voto Orale dello Studente: ");
            scanf("%f", &orale[i]);
        } while (orale[i] < 0 || orale[i] > 10);

        do
        {
            printf("Inserisci il Voto Pratico dello Studente: ");
            scanf("%f", &pratico[i]);
        } while (pratico[i] < 0 || pratico[i] > 10);
    }


    // Inizializzo le variabili per calcolare la media di ogni studente, la media generale
    // e il voto massimo e minimo
    float mediaStud;
    float votoMax;
    float votoMin;
    float sommaMedie = 0.0;

    // Vado a fare la media di ogni studente e a sommarla nelle medie generali
    // poi vado tramite le funzioni trovaFloatMax e trovaFloatMin il voto massimo e minimo
    // e infine stampo a console
    for (int i = 0; i < n_studenti; i++)
    {
        mediaStud = (scritto[i] + orale[i] + pratico[i]) / 3.0;
        sommaMedie += mediaStud;

        votoMax = trovaFloatMax(scritto[i], orale[i], pratico[i]);
        votoMin = trovaFloatMin(scritto[i], orale[i], pratico[i]);

        printf("\nNome: %s\n", nome[i]);
        printf("Cognome: %s\n", cognome[i]);
        printf("Media dello Studente: %.2f\n", mediaStud);
        printf("Voto piu Alto: %.2f\n", votoMax);
        printf("Voto piu Basso: %.2f\n", votoMin);
    }

    // Calcolo e stampo la media totale della classe
    printf("\nMedia della Classe: %.2f\n", sommaMedie / n_studenti);

    // Tramite la funzione trovaMaxInV vado a trovare il voto massimo in ogni materia
    // e lo salvo in delle variabili
    float maxScritto = trovaMaxInV(scritto, n_studenti);
    float maxOrale = trovaMaxInV(orale, n_studenti);
    float maxPratico = trovaMaxInV(pratico, n_studenti);

    // Con un for cerco il voto massimo di scritto nell'array e lo stampo a console
    for (int i = 0; i < n_studenti; i++)
    {
        if (scritto[i] == maxScritto)
        {
            printf("\nNome: %s\n", nome[i]);
            printf("Cognome: %s\n", cognome[i]);
            printf("Voto piu Alto di Scritto: %.2f\n", scritto[i]);
        }
    }

    // Con un for cerco il voto massimo di orale nell'array e lo stampo a console
    for (int i = 0; i < n_studenti; i++)
    {
        if (orale[i] == maxOrale)
        {
            printf("\nNome: %s\n", nome[i]);
            printf("Cognome: %s\n", cognome[i]);
            printf("Voto piu Alto di Orale: %.2f\n", orale[i]);
        }
    }

    // Con un for cerco il voto massimo di pratico nell'array e lo stampo a console
    for (int i = 0; i < n_studenti; i++)
    {
        if (pratico[i] == maxPratico)
        {
            printf("\nNome: %s\n", nome[i]);
            printf("Cognome: %s\n", cognome[i]);
            printf("Voto piu Alto di Pratico: %.2f\n", pratico[i]);
        }
    }

    // Vado ad aprire il file (o a crearlo) e a verificare eventuali errori
    // poi vado a scrivere nel file tramite un for tutti gli studenti con 
    // nome, cognome, i voti e la media dei voti dello studente.
    // Stampo infine la media totale e chiudo il file.
    FILE *fp = fopen("studenti.txt", "w");

    if (fp == NULL)
    {
        printf("Errore nella creazione del file!\n");
    }
    else
    {
        for (int i = 0; i < n_studenti; i++)
        {
            fprintf(fp, "Nome: %s\n", nome[i]);
            fprintf(fp, "Cognome: %s\n", cognome[i]);
            fprintf(fp, "Voto Scritto: %.2f\n", scritto[i]);
            fprintf(fp, "Voto Orale: %.2f\n", orale[i]);
            fprintf(fp, "Voto Pratico: %.2f\n", pratico[i]);
            fprintf(fp, "Media: %.2f\n", (scritto[i] + orale[i] + pratico[i]) / 3.0);
            fprintf(fp, "--------------------------\n");
        }

        fprintf(fp, "Media Totale: %.2f", sommaMedie / n_studenti);
        fclose(fp);
    }


    // Vado con la free a liberare lo spazio allocato dalla malloc di ogni singolo studente
    // e poi di ogni singolo array
    for (int i = 0; i < n_studenti; i++)
    {
        free(nome[i]);
        free(cognome[i]);
    }

    free(nome);
    free(cognome);
    free(scritto);
    free(orale);
    free(pratico);

    printf("\nPremi INVIO per chiudere...");
    while (getchar() != '\n'); // consuma l'Invio rimasto dall'ultima scanf
    getchar(); // aspetta un nuovo Invio da te

    return 0;
}