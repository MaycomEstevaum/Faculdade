#include <stdio.h>
#include <string.h>

typedef struct
{
    char logradouro[72];
    char bairro[72];
    char cidade[72];
    char uf[72];
    char sigla[2];
    char cep[8];
    char lixo[2];
} Endereco; // 300

int main(int argc, char **argv)
{
    FILE *f;
    Endereco e;
    int c = 0;
    int encontrado = 0;

    if (argc != 2)
    {
        fprintf(stderr, "USO: %s [CEP]\n", argv[0]);
        return 1;
    }

    if (strlen(argv[1]) != 8)
    {
        fprintf(stderr, "O CEP deve ter 8 caracteres\n");
        return 1;
    }

    f = fopen("cep_ordenado.dat", "rb");
    if (f == NULL)
    {
        fprintf(stderr, "Erro ao abrir arquivo\n");
        return 1;
    }

    printf("Tamanho da Estrutura: %ld\n\n", sizeof(Endereco));

    fseek(f, 0, SEEK_END);
    long tamanhoBytes = ftell(f);
    long tamanhoRegistros = tamanhoBytes / sizeof(Endereco);

    long inicio = 0;
    long fim = tamanhoRegistros - 1;

    while (inicio <= fim)
    {
        long meio = (inicio + fim) / 2;
        fseek(f, meio * sizeof(Endereco), SEEK_SET);
        fread(&e, sizeof(Endereco), 1, f);
        c++;

        int cmp = strncmp(argv[1], e.cep, 8);

        if (cmp == 0)
        {
            printf("Logradouro: %.72s\n", e.logradouro);
            printf("Bairro:     %.72s\n", e.bairro);
            printf("Cidade:     %.72s\n", e.cidade);
            printf("UF:         %.72s\n", e.uf);
            printf("Sigla:      %.2s\n", e.sigla);
            printf("CEP:        %.8s\n", e.cep);
            encontrado = 1;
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

    if (!encontrado)
    {
        printf("CEP '%s' nao encontrado.\n", argv[1]);
    }

    printf("Total de leituras: %d\n", c);
    fclose(f);
    return 0;
}