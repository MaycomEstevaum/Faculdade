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

int main(void)
{
    FILE *arqs[K], *saidaFinal;
    Endereco lista[K];
    int ativo[K];
    int arquivosAbertos = K;
    char nome[32];

    for (int i = 0; i < K; i++)
    {
        sprintf(nome, "saida%d.dat", i + 1);
        arqs[i] = fopen(nome, "rb");
        if (arqs[i] == NULL)
        {
            fprintf(stderr, "Erro ao abrir %s\n", nome);
            for (int j = 0; j < i; j++)
                fclose(arqs[j]);
            return 1;
        }

        ativo[i] = 1;
        if (fread(&lista[i], sizeof(Endereco), 1, arqs[i]) != 1)
        {
            ativo[i] = 0;
            arquivosAbertos--;
        }
    }

    saidaFinal = fopen("saida-final.dat", "wb");
    if (saidaFinal == NULL)
    {
        fprintf(stderr, "Erro ao abrir saida-final.dat\n");
        for (int i = 0; i < K; i++)
            fclose(arqs[i]);
        return 1;
    }

    while (arquivosAbertos > 0)
    {
        int indiceMenor = -1;

        for (int i = 0; i < K; i++)
        {
            if (ativo[i])
            {
                if (indiceMenor == -1 || strncmp(lista[i].cep, lista[indiceMenor].cep, 8) < 0)
                    indiceMenor = i;
            }
        }

        if (fwrite(&lista[indiceMenor], sizeof(Endereco), 1, saidaFinal) != 1)
        {
            fprintf(stderr, "Erro ao gravar saida-final.dat\n");
            fclose(saidaFinal);
            for (int i = 0; i < K; i++)
                fclose(arqs[i]);
            return 1;
        }

        if (fread(&lista[indiceMenor], sizeof(Endereco), 1, arqs[indiceMenor]) != 1)
        {
            ativo[indiceMenor] = 0;
            arquivosAbertos--;
        }
    }

    for (int i = 0; i < K; i++)
        fclose(arqs[i]);

    fclose(saidaFinal);

    printf("Intercalacao concluida com sucesso!\n");
    return 0;
}