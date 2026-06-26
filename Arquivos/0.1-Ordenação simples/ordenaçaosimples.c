#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    FILE *arq, *saida1, *saida2;
    Endereco *e;
    long qtd, metade, resto;

    arq = fopen("cep.dat", "rb");
    if (arq == NULL)
    {
        fprintf(stderr, "Erro ao abrir cep.dat\n");
        return 1;
    }

    fseek(arq, 0, SEEK_END);
    qtd = ftell(arq) / sizeof(Endereco);
    rewind(arq);

    e = malloc(sizeof(Endereco) * qtd);
    if (e == NULL)
    {
        fprintf(stderr, "Erro de memoria\n");
        fclose(arq);
        return 1;
    }

    fread(e, sizeof(Endereco), qtd, arq);
    fclose(arq);

    qsort(e, qtd, sizeof(Endereco), compara);

    metade = qtd / 2;
    resto  = qtd - metade;

    saida1 = fopen("cepOrd_1.dat", "wb");
    saida2 = fopen("cepOrd_2.dat", "wb");
    if (saida1 == NULL || saida2 == NULL)
    {
        fprintf(stderr, "Erro ao criar arquivos de saida\n");
        free(e);
        return 1;
    }

    fwrite(e,         sizeof(Endereco), metade, saida1);
    fwrite(e + metade, sizeof(Endereco), resto,  saida2);

    fclose(saida1);
    fclose(saida2);
    free(e);

    printf("cepOrd_1.dat: %ld registros\n", metade);
    printf("cepOrd_2.dat: %ld registros\n", resto);

    return 0;
}