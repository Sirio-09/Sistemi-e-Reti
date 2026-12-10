#include "myLib.cpp"

/// @brief Chiede in input il nome degli utenti finché non si scrive END
/// @param nomi 
/// @return Numero Profili
int sRecupera(char **nomi)
{
    int count = -1;
    char *end = "END";

    do
    {
        count++;
        printf("Inserisci il Nome del Profilo (END per Terminare): ");
        nomi[count] = strLeggi();
        strClean(nomi[count]);

    } while (strcmp(nomi[count], end) != 0);

    return count;
}

/// @brief Genera per profilo un numero casuale da 1 a 10 e poi scrive su file txt il nome e il download per utente
/// @param nomi 
/// @param download 
/// @param nProfili 
void sDownload(char **nomi, int *download, int nProfili)
{
    for (int i = 0; i < nProfili; i++)
    {
        download[i] = genera(1, 10);
    }

    FILE *fp = fopen("log.txt", "w");

    if (fp == NULL)
    {
        printf("Errore nella scrittura del FILE");
    }
    else
    {
        for (int i = 0; i < nProfili; i++)
        {
            fprintf(fp, "Nome: %s\n", nomi[i]);
            fprintf(fp, "Secondi per il Download: %d\n", download[i]);
            fprintf(fp, "--------------------------------\n");
        }
        fclose(fp);
    } 
}

/// @brief Scrive a console un riepilogo composto da nome e downlaod
/// @param nomi 
/// @param download 
/// @param nProfili 
void sRiepilogo(char **nomi, int *download, int nProfili)
{
    for (int i = 0; i < nProfili; i++)
    {
        printf("\nNome: %s", nomi[i]);
        printf("\nSecondo per il Download: %d", download[i]);
        printf("\n--------------------------------");
    }
}

int main()
{
    char **nomi = (char **)malloc((size_t)MAX_str * sizeof(char *));

    int nProfili = sRecupera(nomi);
    printf("\nCi sono %d Profili!\n", nProfili);

    int *download = (int *)malloc((size_t)nProfili * sizeof(int));

    sDownload(nomi, download, nProfili);

    sRiepilogo(nomi, download, nProfili);

    for (int i = 0; i < nProfili; i++)
    {
        free(nomi[i]);
    }

    free(nomi);
    free(download);

    printf("\n\nPremi INVIO per Chiudere il Programma!");
    getchar();

    return 0;
}