#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _Endereco
{
    char logradouro[72];
    char bairro[72];
    char cidade[72];
    char uf[72];
    char sigla[2];
    char cep[8];
    char lixo[2];
} Endereco;

typedef struct _IndiceEndereco
{
    char cep[8];
    long posicao;
} IndiceEndereco;

int compara(const void *a, const void *b)
{
    return strncmp(((IndiceEndereco *)a)->cep, ((IndiceEndereco *)b)->cep, 8);
}

int criar_indice(const char *arquivo_dados, const char *arquivo_indice)
{
    FILE *fDados, *fIndice;
    Endereco e;
    IndiceEndereco *indices;
    long tamanhoArquivo, qtdRegistros, i;

    fDados = fopen(arquivo_dados, "rb");
    if (fDados == NULL)
        return 1;

    fseek(fDados, 0, SEEK_END);
    tamanhoArquivo = ftell(fDados);
    qtdRegistros = tamanhoArquivo / sizeof(Endereco);
    rewind(fDados);

    indices = malloc(qtdRegistros * sizeof(IndiceEndereco));
    if (indices == NULL)
    {
        fclose(fDados);
        return 1;
    }

    for (i = 0; i < qtdRegistros; i++)
    {
        if (fread(&e, sizeof(Endereco), 1, fDados) != 1)
        {
            free(indices);
            fclose(fDados);
            return 1;
        }

        memcpy(indices[i].cep, e.cep, 8);
        indices[i].posicao = i;
    }

    fclose(fDados);

    qsort(indices, qtdRegistros, sizeof(IndiceEndereco), compara);

    fIndice = fopen(arquivo_indice, "wb");
    if (fIndice == NULL)
    {
        free(indices);
        return 1;
    }

    if (fwrite(indices, sizeof(IndiceEndereco), qtdRegistros, fIndice) != (size_t)qtdRegistros)
    {
        free(indices);
        fclose(fIndice);
        return 1;
    }

    fclose(fIndice);
    free(indices);
    return 0;
}

int buscar_cep(const char *arquivo_dados, const char *arquivo_indice, const char *cep_buscado)
{
    FILE *fDados, *fIndice;
    IndiceEndereco idx;
    Endereco e;
    long tamanhoArquivo, qtdIndices;
    long inicio, fim, meio;
    int cmp, achou = 0;

    fIndice = fopen(arquivo_indice, "rb");
    if (fIndice == NULL)
        return 1;

    fseek(fIndice, 0, SEEK_END);
    tamanhoArquivo = ftell(fIndice);
    qtdIndices = tamanhoArquivo / sizeof(IndiceEndereco);

    inicio = 0;
    fim = qtdIndices - 1;

    while (inicio <= fim)
    {
        meio = (inicio + fim) / 2;
        fseek(fIndice, meio * sizeof(IndiceEndereco), SEEK_SET);

        if (fread(&idx, sizeof(IndiceEndereco), 1, fIndice) != 1)
        {
            fclose(fIndice);
            return 1;
        }

        cmp = strncmp(cep_buscado, idx.cep, 8);

        if (cmp == 0)
        {
            achou = 1;
            break;
        }
        else if (cmp < 0)
            fim = meio - 1;
        else
            inicio = meio + 1;
    }

    fclose(fIndice);

    if (!achou)
    {
        printf("CEP nao encontrado\n");
        return 1;
    }

    fDados = fopen(arquivo_dados, "rb");
    if (fDados == NULL)
        return 1;

    fseek(fDados, idx.posicao * sizeof(Endereco), SEEK_SET);

    if (fread(&e, sizeof(Endereco), 1, fDados) != 1)
    {
        fclose(fDados);
        return 1;
    }

    fclose(fDados);

    printf("CEP encontrado.\n\n");
    printf("Logradouro: %.72s\n", e.logradouro);
    printf("Bairro: %.72s\n", e.bairro);
    printf("Cidade: %.72s\n", e.cidade);
    printf("UF: %.72s\n", e.uf);
    printf("Sigla: %.2s\n", e.sigla);
    printf("CEP: %.8s\n", e.cep);
    printf("\nPosicao no arquivo original: %ld\n", idx.posicao);

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Uso: %s [CEP]\n", argv[0]);
        return 1;
    }

    if (strlen(argv[1]) != 8)
    {
        printf("O CEP deve ter 8 caracteres\n");
        return 1;
    }

    if (criar_indice("cep.dat", "indice-ordenado.dat") != 0)
    {
        printf("Erro ao criar indice\n");
        return 1;
    }

    return buscar_cep("cep.dat", "indice-ordenado.dat", argv[1]);
}