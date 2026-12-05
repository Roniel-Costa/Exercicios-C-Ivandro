/*
	Name: Sistema de Reserva do hotel fazenda
	Author: Roniel Magalh�es Costa
	Date: 12/11/26 18:31
	Description: 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX 10


typedef struct {
	int NUMERO;
	char HOSPEDE[50];
	bool OCUPADO;
} QUARTO;

void INICIALIZAR (QUARTO QUARTOS[])
{
	for (int i = 0; i < MAX ; i++)
	{
		QUARTOS[i].NUMERO = i;
		strcpy(QUARTOS[i].HOSPEDE, " ");
		QUARTOS[i].OCUPADO = false;
	}	
}

void RECULPERAR(QUARTO QUARTOS[])
{
	FILE *arq = fopen("hotel.txt", "r");
    if (arq == NULL)
    {
        INICIALIZAR(QUARTOS);
    } else
    {   
        int ocupado_int;
        for (int i = 0; i < MAX; i++)
        {
            fscanf(arq, "%d ; %d; %49[^\n]\n", &QUARTOS[i].NUMERO, &ocupado_int, QUARTOS[i].HOSPEDE);

            QUARTOS[i].OCUPADO = (ocupado_int == 1);

            if (!QUARTOS[i].OCUPADO)
            {
                strcpy(QUARTOS[i].HOSPEDE, " ");
            }
            
        }
        fclose(arq);
    }
}

void SALVAR(QUARTO QUARTOS[])
{
	FILE *arq = fopen("hotel.txt", "w");
    if (arq == NULL)
    {
        printf("Erro ao abrir o arquivo para salvar\n");
        return ;
    }
    
	for(int i = 0; i < MAX; i++)
	{
        if (QUARTOS[i].OCUPADO == true) {
        fprintf(arq, "%d;1;%s\n", QUARTOS[i].NUMERO, QUARTOS[i].HOSPEDE);
        } else {
            fprintf(arq, "%d;0;VAZIO\n", QUARTOS[i].NUMERO);
        }
    }
    fclose(arq);
}

void RESERVAR(QUARTO QUARTOS[], int NUM_Q)
{
	if (NUM_Q < 1 || NUM_Q > MAX){
		printf("Quarto inv�lido");
	}
	else if(QUARTOS[NUM_Q].OCUPADO == true){
		printf("Quarto j� ocupado");
		
	}
	else{
		printf("Nome do h�spede: ");
		scanf("%s", &QUARTOS[NUM_Q].HOSPEDE);
		QUARTOS[NUM_Q].OCUPADO = true;
		printf("Reserva confirmada");
			
	}
}

void LIBERAR(QUARTO QUARTOS[], int NUM_Q)
{

	if (NUM_Q < 1 || NUM_Q > MAX)
	{
		printf("Quarto inv�lido\n");
	}
	
	else if (QUARTOS[NUM_Q].OCUPADO == false)
	{
		printf("Quarto j� est� livre\n");
	}
	
	else{
		QUARTOS[NUM_Q].OCUPADO = false;
		strcpy(QUARTOS[NUM_Q].HOSPEDE, " ");
		printf("Quarto liberado");	
	}
	
}

void CONSULTAR(QUARTO QUARTOS[], int NUM_Q)
{
	if (NUM_Q < 1 || NUM_Q > MAX)
	{
		printf("Quarto Inv�lido\n");
	}
	
	else if (QUARTOS[NUM_Q].OCUPADO == false)
	{
		printf("Quarto livre\n");
	}
	
	else{
		printf("Hospede: %s", QUARTOS[NUM_Q].HOSPEDE);
	}
}

int TAXA_OCUPACAO(QUARTO QUARTOS[])
{
	int CONT = 0;
	for (int i = 0; i < MAX; i++)
	{
		if (QUARTOS[i].OCUPADO == true)
		{
			CONT = CONT + 1;
		}
	}
	
	int TAXA_OCUPACAO = (CONT * 100) / MAX;
	
	return TAXA_OCUPACAO;
}

int PRIMEIRO_LIVRE(QUARTO QUARTOS[])
{
	int PRIMEIRO_LIVRE = -1;
	
	for(int i = 0; i < MAX; i++)
	{
		if (QUARTOS[i].OCUPADO == false || PRIMEIRO_LIVRE == -1)
		{
			PRIMEIRO_LIVRE = i;
		}
	}
	
	return PRIMEIRO_LIVRE;
}

void LISTAR_LIVRES(QUARTO QUARTOS[])
{
	printf("=== QUARTOS LIVRES ===");
	
	for(int i = 0; i < MAX; i++)
	{
		if (QUARTOS[i].OCUPADO == false)
		{
			printf("Quarto %d \n", QUARTOS[i].NUMERO);
		}
	}
}
	
void MENU()
{
	printf(" 1_Reservar 2_Liberar 3_Consultar 4_Livres 5_Ocupacao 0_Sair \n");
}


int main (void)
	{
		QUARTO QUARTOS[10];
		int OPCAO, NUM;
		
		RECULPERAR(QUARTOS);
		OPCAO = -1;
		
		while (OPCAO != 0)
		{
			MENU();
			printf("Escreva a opcao desejada! ");
			scanf("%d", &OPCAO);
			
			if (OPCAO != 0)
			{
				switch (OPCAO)
				{
					case 1:
						printf("Numero do quarto");
						scanf("%d", &NUM);
						RESERVAR(QUARTOS, NUM);
						break;
					
					case 2:
						printf("Numero do quarto");
						scanf("%d", &NUM);
						LIBERAR(QUARTOS, NUM);
						break;
					
					case 3:
						printf("Numero do quarto");
						scanf("%d", &NUM);
						CONSULTAR(QUARTOS, NUM);
						break;
						
					case 4:
						LISTAR_LIVRES(QUARTOS);
						printf("Primeiro livre: %d", PRIMEIRO_LIVRE(QUARTOS));
						break;
						
					case 5:
						printf("Taxa de ocupacao: %d %%", TAXA_OCUPACAO(QUARTOS));
						
					default:
						break;

				}
			}
		}
		SALVAR(QUARTOS);
		return 0;
	}
