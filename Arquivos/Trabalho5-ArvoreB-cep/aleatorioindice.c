#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    FILE *f = fopen("cep.dat", "rb");
    FILE *saida = fopen("cep80.dat", "wb");
    FILE *saida2 = fopen("cep2.dat", "wb");

    if (!f || !saida || !saida2)
    {
        fprintf(stderr, "Erro ao abrir arquivo\n");
        return 1;
    }

    Endereco e;
    fseek(f, 0, SEEK_END);
    long tamdeBytes = ftell(f);
    long tamdeRegistros = tamdeBytes / sizeof(Endereco);
    rewind(f);
    srand(time(NULL));

    long entra = 0;
    long contSaida = 0;
    long contSaida2 = 0;

    for (int i = 0; i < tamdeRegistros; i++)
    {
        double random_num = 1.0 * rand() / RAND_MAX;

        if (fread(&e, sizeof(Endereco), 1, f) != 1)
            break;

        if (random_num < 0.8)
        {
            if (entra % 2 != 0)
            {
                fwrite(&e, sizeof(Endereco), 1, saida);
                contSaida++;
            }
            else
            {
                fwrite(&e, sizeof(Endereco), 1, saida2);
                contSaida2++;
            }
        }
        entra++;
    }

    printf("Registros gravados em cep80.dat: %ld\n", contSaida);
    printf("Registros gravados em cep2.dat:  %ld\n", contSaida2);
    printf("Total processado:                %ld\n", entra);

    fclose(f);
    fclose(saida);
    fclose(saida2);
    return 0;
}