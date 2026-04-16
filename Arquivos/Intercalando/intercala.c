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

int cmp_cep(const void *a, const void *b)
{
    return strncmp(((const Endereco *)a)->cep, ((const Endereco *)b)->cep, 8);
}

void limpar_temporarios(void)
{
    char nome[64];

    for (int fase = 0; fase < 100; fase++)
    {
        for (int bloco = 0; bloco < 1000; bloco++)
        {
            sprintf(nome, "temp_f%d_%d.dat", fase, bloco);
            remove(nome);
        }
    }
}

int gerar_blocos(const char *arquivo, int k)
{
    FILE *arq = fopen(arquivo, "rb");
    if (!arq)
    {
        printf("Erro ao abrir '%s'.\n", arquivo);
        return -1;
    }

    if (fseek(arq, 0, SEEK_END) != 0)
    {
        printf("Erro ao posicionar no fim de '%s'.\n", arquivo);
        fclose(arq);
        return -1;
    }

    long tamanho = ftell(arq);
    if (tamanho < 0)
    {
        printf("Erro ao obter tamanho de '%s'.\n", arquivo);
        fclose(arq);
        return -1;
    }

    if (tamanho % sizeof(Endereco) != 0)
    {
        printf("Arquivo '%s' inconsistente.\n", arquivo);
        fclose(arq);
        return -1;
    }

    rewind(arq);

    long total = tamanho / sizeof(Endereco);
    if (total == 0)
    {
        printf("Arquivo '%s' vazio.\n", arquivo);
        fclose(arq);
        return -1;
    }

    long base = total / k;
    long resto = total % k;
    int qtd_blocos = 0;

    for (int i = 0; i < k; i++)
    {
        long qtd = base + (i < resto ? 1 : 0);
        if (qtd <= 0)
            continue;

        Endereco *vetor = malloc(qtd * sizeof(Endereco));
        if (!vetor)
        {
            printf("Erro de memoria no bloco %d.\n", i);
            fclose(arq);
            return -1;
        }

        size_t lidos = fread(vetor, sizeof(Endereco), qtd, arq);
        if (lidos != qtd)
        {
            printf("Erro ao ler bloco %d.\n", i);
            free(vetor);
            fclose(arq);
            return -1;
        }

        qsort(vetor, qtd, sizeof(Endereco), cmp_cep);

        char nome_temp[64];
        sprintf(nome_temp, "temp_f0_%d.dat", i);

        FILE *temp = fopen(nome_temp, "wb");
        if (!temp)
        {
            printf("Erro ao criar '%s'.\n", nome_temp);
            free(vetor);
            fclose(arq);
            return -1;
        }

        size_t gravados = fwrite(vetor, sizeof(Endereco), qtd, temp);
        if (gravados != qtd)
        {
            printf("Erro ao gravar '%s'.\n", nome_temp);
            fclose(temp);
            free(vetor);
            fclose(arq);
            return -1;
        }

        fclose(temp);
        free(vetor);
        qtd_blocos++;
    }

    fclose(arq);
    return qtd_blocos;
}

int mesclar_arquivos(const char *arq1, const char *arq2, const char *saida)
{
    FILE *a = fopen(arq1, "rb");
    if (!a)
    {
        printf("Erro ao abrir '%s'.\n", arq1);
        return -1;
    }

    FILE *b = fopen(arq2, "rb");
    if (!b)
    {
        printf("Erro ao abrir '%s'.\n", arq2);
        fclose(a);
        return -1;
    }

    FILE *out = fopen(saida, "wb");
    if (!out)
    {
        printf("Erro ao criar '%s'.\n", saida);
        fclose(a);
        fclose(b);
        return -1;
    }

    Endereco ea, eb;
    size_t tem_a = fread(&ea, sizeof(Endereco), 1, a);
    size_t tem_b = fread(&eb, sizeof(Endereco), 1, b);

    while (tem_a && tem_b)
    {
        if (cmp_cep(&ea, &eb) <= 0)
        {
            if (fwrite(&ea, sizeof(Endereco), 1, out) != 1)
            {
                printf("Erro ao gravar '%s'.\n", saida);
                fclose(a);
                fclose(b);
                fclose(out);
                return -1;
            }
            tem_a = fread(&ea, sizeof(Endereco), 1, a);
        }
        else
        {
            if (fwrite(&eb, sizeof(Endereco), 1, out) != 1)
            {
                printf("Erro ao gravar '%s'.\n", saida);
                fclose(a);
                fclose(b);
                fclose(out);
                return -1;
            }
            tem_b = fread(&eb, sizeof(Endereco), 1, b);
        }
    }

    while (tem_a)
    {
        if (fwrite(&ea, sizeof(Endereco), 1, out) != 1)
        {
            printf("Erro ao gravar restante de '%s'.\n", arq1);
            fclose(a);
            fclose(b);
            fclose(out);
            return -1;
        }
        tem_a = fread(&ea, sizeof(Endereco), 1, a);
    }

    while (tem_b)
    {
        if (fwrite(&eb, sizeof(Endereco), 1, out) != 1)
        {
            printf("Erro ao gravar restante de '%s'.\n", arq2);
            fclose(a);
            fclose(b);
            fclose(out);
            return -1;
        }
        tem_b = fread(&eb, sizeof(Endereco), 1, b);
    }

    fclose(a);
    fclose(b);
    fclose(out);

    remove(arq1);
    remove(arq2);

    return 0;
}

int mesclar_blocos(int total_blocos)
{
    int qtd_atual = total_blocos;
    int fase = 0;

    while (qtd_atual > 1)
    {
        int qtd_nova = 0;

        for (int i = 0; i < qtd_atual; i += 2)
        {
            char nome1[64], nome2[64], nome_saida[64];

            sprintf(nome1, "temp_f%d_%d.dat", fase, i);
            sprintf(nome_saida, "temp_f%d_%d.dat", fase + 1, qtd_nova);

            if (i + 1 < qtd_atual)
            {
                sprintf(nome2, "temp_f%d_%d.dat", fase, i + 1);

                if (mesclar_arquivos(nome1, nome2, nome_saida) != 0)
                {
                    return -1;
                }
            }
            else
            {
                if (rename(nome1, nome_saida) != 0)
                {
                    printf("Erro ao renomear '%s' para '%s'.\n", nome1, nome_saida);
                    return -1;
                }
            }

            qtd_nova++;
        }

        qtd_atual = qtd_nova;
        fase++;
    }

    return fase;
}

int main(int argc, char **argv)
{
    int k;

    if (argc != 2)
    {
        printf("Uso: %s <k>\n", argv[0]);
        return 1;
    }

    char *fim;
    k = (int)strtol(argv[1], &fim, 10);

    if (*fim != '\0' || k <= 0)
    {
        printf("Valor de k invalido.\n");
        return 1;
    }

    limpar_temporarios();

    int blocos = gerar_blocos("cep.dat", k);
    if (blocos <= 0)
    {
        printf("Erro na criacao dos blocos.\n");
        return 1;
    }

    int fase_final = mesclar_blocos(blocos);
    if (fase_final < 0)
    {
        printf("Erro na intercalacao dos blocos.\n");
        return 1;
    }

    char nome_final[64];
    sprintf(nome_final, "temp_f%d_0.dat", fase_final);

    if (rename(nome_final, "cep_ordenado.dat") != 0)
    {
        printf("Erro ao gerar 'cep_ordenado.dat'.\n");
        return 1;
    }

    printf("Sucesso! Arquivo 'cep_ordenado.dat' gerado.\n");
    return 0;
}