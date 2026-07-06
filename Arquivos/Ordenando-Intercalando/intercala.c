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
void intercala(char *nomeA, char *nomeB, char *nomeSaida)
{
    FILE *a = fopen(nomeA, "rb");
    FILE *b = fopen(nomeB, "rb");
    FILE *saida = fopen(nomeSaida, "wb");
    if (a == NULL || b == NULL || saida == NULL)
    {
        fprintf(stderr, "Erro ao abrir arquivos em intercala(%s, %s)\n", nomeA, nomeB);
        if (a)
            fclose(a);
        if (b)
            fclose(b);
        if (saida)
            fclose(saida);
        exit(1);
    }
    Endereco ea, eb;
    int leuA = fread(&ea, sizeof(Endereco), 1, a);
    int leuB = fread(&eb, sizeof(Endereco), 1, b);
    while (leuA && leuB)
    {
        if (compara(&ea, &eb) <= 0)
        {
            fwrite(&ea, sizeof(Endereco), 1, saida);
            leuA = fread(&ea, sizeof(Endereco), 1, a);
        }
        else
        {
            fwrite(&eb, sizeof(Endereco), 1, saida);
            leuB = fread(&eb, sizeof(Endereco), 1, b);
        }
    }
    while (leuA)
    {
        fwrite(&ea, sizeof(Endereco), 1, saida);
        leuA = fread(&ea, sizeof(Endereco), 1, a);
    }
    while (leuB)
    {
        fwrite(&eb, sizeof(Endereco), 1, saida);
        leuB = fread(&eb, sizeof(Endereco), 1, b);
    }
    fclose(a);
    fclose(b);
    fclose(saida);
}
void gerenciaIntercala(int k)
{
    char nomes[200][32];
    int totalArquivos = k;
    int atual = 0;
    for (int i = 0; i < k; i++)
        sprintf(nomes[i], "saida%d.dat", i + 1);
    while (totalArquivos - atual > 1)
    {
        char *arq1 = nomes[atual++];
        char *arq2 = nomes[atual++];
        char nomeSaida[32];
        sprintf(nomeSaida, "temporario%d.dat", totalArquivos);
        strcpy(nomes[totalArquivos], nomeSaida);
        printf("Intercalando %s + %s -> %s\n", arq1, arq2, nomeSaida);
        intercala(arq1, arq2, nomeSaida);
        remove(arq1);
        remove(arq2);
        totalArquivos++;
    }
    rename(nomes[totalArquivos - 1], "cep_ordenado.dat");
    printf("Arquivo final ordenado: cep_ordenado.dat\n");
}
int main(void)
{
    gerenciaIntercala(K);
    return 0;
}