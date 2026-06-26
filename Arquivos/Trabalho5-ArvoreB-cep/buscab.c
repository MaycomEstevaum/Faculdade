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
    FILE *saida = fopen("saida.dat", "wb");
    FILE *f2 = fopen("cep2.dat", "rb");
    ArvoreB *a = ArvoreB_Abre("arvore.dat");

    if (!saida || !f2 || !a)
    {
        fprintf(stderr, "Erro ao abrir arquivo\n");
        return 1;
    }

    Endereco e;
    int contador_lidos = 0;
    int contador_intersecao = 0;

    while (fread(&e, sizeof(Endereco), 1, f2) == 1)
    {
        char chave[TAM_CHAVE];
        memcpy(chave, e.cep, TAM_CHAVE);

        if (ArvoreB_Busca(a, chave) != -1)
        {
            fwrite(&e, sizeof(Endereco), 1, saida);
            contador_intersecao++;
        }
        contador_lidos++;
    }

    printf("Total lidos:             %d\n", contador_lidos);
    printf("Total intersecao:        %d\n", contador_intersecao);

    fclose(f2);
    fclose(saida);
    ArvoreB_Fecha(a);
    return 0;
}