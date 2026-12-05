#include <stdio.h>

const int MAX = 3;

typedef struct 
{
    char NOME[50];
    float NOTA;
}ALUNO;


int main (void)
{
    ALUNO turma[MAX];
    FILE *arq = fopen("notas.txt", "r");
    
    if (arq == NULL)
    {
        printf("Erro ao abrir o arquivo\n");
        return 1;
    }

    for (int i = 0; i < MAX; i++)
    {
        fscanf(arq, "%49s %f", turma[i].NOME, &turma[i].NOTA);
    }
    
    for (int i = 0; i < MAX; i++)
    {
        printf("[%d] Nome: %s | Nota: %.1f\n", i, turma[i].NOME, turma[i].NOTA);
    }
    
    fclose(arq);
    
    return 0;
}