#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char cep[8]; long posicao; } IndiceEndereco;
typedef struct {
    char logradouro[72], bairro[72], cidade[72], uf[72];
    char sigla[2], cep[8], lixo[2];
} Endereco;

int main(int argc, char **argv)
{
    FILE *fIndice, *fDados;
    IndiceEndereco idx;
    Endereco e;
    long qtdIndices, inicio, fim, meio;
    int cmp, achou = 0, contador = 0;

    if (argc != 2)
    {
        fprintf(stderr, "Uso: %s [CEP]\n", argv[0]);
        return 1;
    }

    if (strlen(argv[1]) != 8)
    {
        fprintf(stderr, "CEP deve ter 8 caracteres\n");
        return 1;
    }

    fIndice = fopen("indice-ordenado.dat", "rb");
    if (fIndice == NULL)
    {
        fprintf(stderr, "Erro ao abrir indice-ordenado.dat\n");
        return 1;
    }

    fseek(fIndice, 0, SEEK_END);
    qtdIndices = ftell(fIndice) / sizeof(IndiceEndereco);

    inicio = 0;
    fim = qtdIndices - 1;

    while (inicio <= fim)
    {
        contador++;
        meio = (inicio + fim) / 2;

        fseek(fIndice, meio * sizeof(IndiceEndereco), SEEK_SET);
        if (fread(&idx, sizeof(IndiceEndereco), 1, fIndice) != 1)
        {
            fprintf(stderr, "Erro ao ler indice\n");
            fclose(fIndice);
            return 1;
        }

        cmp = strncmp(argv[1], idx.cep, 8);

        if (cmp == 0)
        {
            achou = 1;
            break;
        }
        else if (cmp < 0)
        {
            fim = meio - 1;
        }
        else
        {
            inicio = meio + 1;
        }
    }

    fclose(fIndice);

    printf("Total de leituras: %d\n\n", contador);

    if (!achou)
    {
        printf("CEP '%s' nao encontrado.\n", argv[1]);
        return 1;
    }

    fDados = fopen("cep.dat", "rb");
    if (fDados == NULL)
    {
        fprintf(stderr, "Erro ao abrir cep.dat\n");
        return 1;
    }

    fseek(fDados, idx.posicao * sizeof(Endereco), SEEK_SET);
    if (fread(&e, sizeof(Endereco), 1, fDados) != 1)
    {
        fprintf(stderr, "Erro ao ler endereco\n");
        fclose(fDados);
        return 1;
    }
    fclose(fDados);

    printf("Logradouro: %.72s\n", e.logradouro);
    printf("Bairro:     %.72s\n", e.bairro);
    printf("Cidade:     %.72s\n", e.cidade);
    printf("UF:         %.72s\n", e.uf);
    printf("Sigla:      %.2s\n",  e.sigla);
    printf("CEP:        %.8s\n",  e.cep);

    return 0;
}