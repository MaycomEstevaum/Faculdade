#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char cep[8]; long posicao; } IndiceEndereco;
typedef struct {
    char logradouro[72], bairro[72], cidade[72], uf[72];
    char sigla[2], cep[8], lixo[2];
} Endereco;

int compara(const void *a, const void *b)
{
    return strncmp(((IndiceEndereco *)a)->cep, ((IndiceEndereco *)b)->cep, 8);
}

int main(void)
{
    FILE *f, *saida;
    Endereco e;
    long i = 0, numEndereco;

    f = fopen("cep.dat", "rb");
    if (f == NULL)
    {
        fprintf(stderr, "Erro ao abrir cep.dat\n");
        return 1;
    }

    fseek(f, 0, SEEK_END);
    numEndereco = ftell(f) / sizeof(Endereco);
    rewind(f);

    printf("Registros: %ld\n", numEndereco);

    IndiceEndereco *indices = malloc(numEndereco * sizeof(IndiceEndereco));
    if (indices == NULL)
    {
        fprintf(stderr, "Erro de memoria\n");
        fclose(f);
        return 1;
    }

    while (fread(&e, sizeof(Endereco), 1, f) == 1)
    {
        memcpy(indices[i].cep, e.cep, 8);
        indices[i].posicao = i;
        i++;
    }
    fclose(f);

    qsort(indices, numEndereco, sizeof(IndiceEndereco), compara);

    saida = fopen("indice-ordenado.dat", "wb");
    if (saida == NULL)
    {
        fprintf(stderr, "Erro ao criar indice\n");
        free(indices);
        return 1;
    }

    fwrite(indices, sizeof(IndiceEndereco), numEndereco, saida);
    fclose(saida);
    free(indices);

    printf("Indice gerado com sucesso!\n");
    return 0;
}