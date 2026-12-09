#include "myLib.cpp"

int main() {

    int n_studenti;
    int isCorrect = 0;
    do{
        printf("Inserisci il numero di Studenti: ");
        n_studenti = scanf("%d", &n_studenti);

        if(n_studenti > 0){
            isCorrect = 1;
        }

    }while(isCorrect == 0);


    char **nome = (char**)malloc((size_t)n_studenti * sizeof(char*));
    char **cognome = (char**)malloc((size_t)n_studenti * sizeof(char*));

    return 0;
}

