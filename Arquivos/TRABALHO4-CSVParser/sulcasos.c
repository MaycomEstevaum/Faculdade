#include <stdio.h>
#include <stdlib.h>
#include "CSVParser.h"
#include <string.h>

// Total casos e mortes América do Sul - Covid
#define READ_BUF_SIZE 8192

void callback(char **cols, int ncols, void *userData)
{
    long long *counts = (long long *)userData;

    // cols[1] -> continente
    // cols[5] -> new_cases
    // cols[8] -> new_deaths
    if (strncmp(cols[1], "South America", 13) == 0)
    {
        // counts[0] -> total linhas
        // counts[1] -> total casos
        // counts[2] -> total mortes
        counts[1] += atoll(cols[5]);
        counts[2] += atoll(cols[8]);
    }
    (counts[0])++;
}

int main()
{
    // qtds[0] -> total linhas
    // qtds[1] -> total casos
    // qtds[2] -> total mortes
    long long qtds[3] = {0};
    int qt;
    char *buf = (char *)malloc(READ_BUF_SIZE);

    if (!buf)
    {
        printf("Erro ao alocar memória.\n");
        return 1;
    }

    CSVParser csv;
    CSVParser_init(&csv);

    FILE *f = fopen("./owid-covid-data.csv", "rb");

    if (f)
    {
        qt = fread(buf, 1, READ_BUF_SIZE, f);
        while (qt > 0)
        {
            CSVParser_processLines(&csv, buf, qt, callback, qtds);
            qt = fread(buf, 1, READ_BUF_SIZE, f);
        }
        fclose(f);
        CSVParser_processLines(&csv, "\n", 1, callback, qtds);

        printf("Total rows: %lld\n", qtds[0]);
        printf("Total Casos: %lld\n", qtds[1]);
        printf("Total Mortes: %lld\n", qtds[2]);
    }
    else
    {
        printf("Erro ao abrir o arquivo.\n");
        free(buf);
        return 1;
    }

    free(buf);
    return 0;
}