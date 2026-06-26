#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ArvoreB.h"

typedef struct _Endereco Endereco;

struct _Endereco
{
    char logradouro[72];
    char bairro[72];
    char cidade[72];
    char uf[72];
    char sigla[2];
    char cep[8];
    char lixo[2];
};

int main()
{
    ArvoreB *a = ArvoreB_Abre("arvore.dat");
    FILE *f = fopen("cep80.dat", "rb");

    if (!f || !a)
    {
        fprintf(stderr, "Erro ao abrir arquivo\n");
        return 1;
    }

    Endereco e;
    int posicao = 0;

    fseek(f, 0, SEEK_END);
    long tamBytes = ftell(f);
    long tamRegistro = tamBytes / sizeof(Endereco);
    rewind(f);

    for (int i = 0; i < tamRegistro; i++)
    {
        if (fread(&e, sizeof(Endereco), 1, f) != 1)
            break;

        char chave[TAM_CHAVE];
        memcpy(chave, e.cep, TAM_CHAVE);
        ArvoreB_Insere(a, chave, posicao);

        if (posicao % 10000 == 0)
        {
            printf(".");
            fflush(stdout);
        }

        posicao++;
    }

    printf("\nTotal indexado: %d\n", posicao);

    fclose(f);
    ArvoreB_Fecha(a);
    return 0;
}