#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define K 4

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

int compara(const void *e1, const void *e2)
{
    return strncmp(((Endereco *)e1)->cep, ((Endereco *)e2)->cep, 8);
}

int main(void)
{
    FILE *arq, *saida;
    Endereco *e;
    long numRegistros;
    int tamanhoNormal, resto;
    char nomeArq[32];

    arq = fopen("cep.dat", "rb");
    if (arq == NULL)
    {
        fprintf(stderr, "Erro ao abrir cep.dat\n");
        return 1;
    }

    fseek(arq, 0, SEEK_END);
    numRegistros = ftell(arq) / sizeof(Endereco);
    rewind(arq);

    if (numRegistros == 0)
    {
        fprintf(stderr, "Arquivo vazio\n");
        fclose(arq);
        return 1;
    }

    tamanhoNormal = numRegistros / K;
    resto = numRegistros % K;

    e = malloc(sizeof(Endereco) * (tamanhoNormal + resto));
    if (e == NULL)
    {
        fprintf(stderr, "Erro de memoria\n");
        fclose(arq);
        return 1;
    }

    for (int i = 0; i < K; i++)
    {
        int qtdAtual = (i != K - 1) ? tamanhoNormal : tamanhoNormal + resto;

        if (fread(e, sizeof(Endereco), qtdAtual, arq) != qtdAtual)
        {
            fprintf(stderr, "Erro ao ler bloco %d\n", i + 1);
            free(e);
            fclose(arq);
            return 1;
        }

        qsort(e, qtdAtual, sizeof(Endereco), compara);

        snprintf(nomeArq, sizeof(nomeArq), "saida%d.dat", i + 1);

        saida = fopen(nomeArq, "wb");
        if (saida == NULL)
        {
            fprintf(stderr, "Erro ao criar %s\n", nomeArq);
            free(e);
            fclose(arq);
            return 1;
        }

        fwrite(e, sizeof(Endereco), qtdAtual, saida);
        fclose(saida);

        printf("Bloco %d gerado: %d registros\n", i + 1, qtdAtual);
    }

    free(e);
    fclose(arq);

    printf("Blocos gerados com sucesso!\n");
    return 0;
}