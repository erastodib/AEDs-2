#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define DEFAULT 1024
#define TAM_TAB 31
#define TAM_RESERVA 19

// CLASSE DATA ===================================================================================

typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

Data parseData(char *str) {
    Data data = {0, 0, 0};
    if (!str) return data;

    char copia[64];
    strncpy(copia, str, sizeof(copia) - 1);
    copia[sizeof(copia) - 1] = '\0';
    copia[strcspn(copia, "\r\n")] = '\0';

    char *parte = strtok(copia, "-");
    if (parte) data.ano = atoi(parte);

    parte = strtok(NULL, "-");
    if (parte) data.mes = atoi(parte);

    parte = strtok(NULL, "-");
    if (parte) data.dia = atoi(parte);

    return data;
}

void formatData(Data d, char *buffer) {
    sprintf(buffer, "%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

// CLASSE VEICULO ================================================================================

typedef struct {
    int id;
    char marca[DEFAULT];
    char modelo[DEFAULT];
    int ano;
    char categoria[DEFAULT];
    char combustivel[DEFAULT];
    int cilindros;
    double cilindrada;
    char transmissao[DEFAULT];
    char tracao[DEFAULT];
    double consumoCidade;
    double consumoEstrada;
    double co2;
    bool turbo;
    Data dataRegistro;
} Veiculo;

Veiculo *parseVeiculo(char *str) {
    Veiculo *v = (Veiculo *)malloc(sizeof(Veiculo));
    if (!v) return NULL;

    memset(v, 0, sizeof(Veiculo));
    str[strcspn(str, "\r\n")] = '\0';

    char *parte = strtok(str, ",");
    if (parte) v->id = atoi(parte);

    parte = strtok(NULL, ",");
    if (parte) strcpy(v->marca, parte);

    parte = strtok(NULL, ",");
    if (parte) strcpy(v->modelo, parte);

    parte = strtok(NULL, ",");
    if (parte) v->ano = atoi(parte);

    parte = strtok(NULL, ",");
    if (parte) strcpy(v->categoria, parte);

    parte = strtok(NULL, ",");
    if (parte) strcpy(v->combustivel, parte);

    parte = strtok(NULL, ",");
    if (parte) v->cilindros = atoi(parte);

    parte = strtok(NULL, ",");
    if (parte) v->cilindrada = atof(parte);

    parte = strtok(NULL, ",");
    if (parte) strcpy(v->transmissao, parte);

    parte = strtok(NULL, ",");
    if (parte) strcpy(v->tracao, parte);

    parte = strtok(NULL, ",");
    if (parte) v->consumoCidade = atof(parte);

    parte = strtok(NULL, ",");
    if (parte) v->consumoEstrada = atof(parte);

    parte = strtok(NULL, ",");
    if (parte) v->co2 = atof(parte);

    parte = strtok(NULL, ",");
    if (parte) v->turbo = (strcmp(parte, "true") == 0);

    parte = strtok(NULL, ",");
    if (parte) v->dataRegistro = parseData(parte);

    return v;
}

void formatVeiculo(Veiculo v, char *buffer) {
    char data[20];
    char combustivel[DEFAULT];

    formatData(v.dataRegistro, data);
    strcpy(combustivel, v.combustivel);

    for (int i = 0; combustivel[i] != '\0'; i++) {
        if (combustivel[i] == ';') {
            combustivel[i] = ',';
        }
    }

    sprintf(
        buffer,
        "[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %s ## %s]",
        v.id,
        v.marca,
        v.modelo,
        v.ano,
        v.categoria,
        combustivel,
        v.cilindros,
        v.cilindrada,
        v.transmissao,
        v.tracao,
        v.consumoCidade,
        v.consumoEstrada,
        v.co2,
        v.turbo ? "true" : "false",
        data
    );
}

// CSV ===========================================================================================

Veiculo *lerCsv(char *caminhoArquivo, int *n) {
    FILE *arquivo = fopen(caminhoArquivo, "r");
    if (arquivo == NULL) {
        *n = 0;
        return NULL;
    }

    int cap = 10;
    Veiculo *array = (Veiculo *)malloc(cap * sizeof(Veiculo));
    if (!array) {
        fclose(arquivo);
        *n = 0;
        return NULL;
    }

    char linha[DEFAULT];
    fgets(linha, sizeof(linha), arquivo);

    *n = 0;
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (*n == cap) {
            cap *= 2;
            Veiculo *temp = (Veiculo *)realloc(array, cap * sizeof(Veiculo));
            if (!temp) break;
            array = temp;
        }

        Veiculo *v = parseVeiculo(linha);
        if (v) {
            array[*n] = *v;
            (*n)++;
            free(v);
        }
    }

    fclose(arquivo);
    return array;
}

// TABELA HASH DIRETA COM RESERVA ===============================================================

typedef struct {
    Veiculo veiculo;
    bool ocupado;
} CelulaReserva;

typedef struct {
    CelulaReserva tabela[TAM_TAB + TAM_RESERVA];
    int tamTab;
    int tamReserva;
    int numReserva;
} HashReserva;

void hash_init(HashReserva *h) {
    h->tamTab = TAM_TAB;
    h->tamReserva = TAM_RESERVA;
    h->numReserva = 0;
    for (int i = 0; i < TAM_TAB + TAM_RESERVA; i++) {
        h->tabela[i].ocupado = false;
    }
}

int asciiModelo(const char *modelo) {
    int soma = 0;
    for (int i = 0; modelo[i] != '\0'; i++) {
        soma += (unsigned char)modelo[i];
    }
    return soma;
}

int hashPos(const char *modelo, int tamTab) {
    return asciiModelo(modelo) % tamTab;
}

int buscarPosicao(const HashReserva *h, const char *str) {
    int pos = hashPos(str, h->tamTab);
    if (h->tabela[pos].ocupado && strcmp(h->tabela[pos].veiculo.modelo, str) == 0) {
        return pos;
    }

    for (int i = 0; i < h->numReserva; i++) {
        int posReserva = h->tamTab + i;
        if (h->tabela[posReserva].ocupado && strcmp(h->tabela[posReserva].veiculo.modelo, str) == 0) {
            return posReserva;
        }
    }

    return -1;
}

void inserir(HashReserva *h, Veiculo x) {
    if (!h) return;
    if (buscarPosicao(h, x.modelo) != -1) return;

    int pos = hashPos(x.modelo, h->tamTab);
    if (!h->tabela[pos].ocupado) {
        h->tabela[pos].veiculo = x;
        h->tabela[pos].ocupado = true;
    } else if (h->numReserva < h->tamReserva) {
        int posReserva = h->tamTab + h->numReserva;
        h->tabela[posReserva].veiculo = x;
        h->tabela[posReserva].ocupado = true;
        h->numReserva++;
    } else {
        printf("%s\n", x.modelo);
    }
}

bool pesquisar(const HashReserva *h, const char *str) {
    int pos = buscarPosicao(h, str);
    if (pos != -1) {
        char buffer[DEFAULT];
        formatVeiculo(h->tabela[pos].veiculo, buffer);
        printf("%d %s\n", pos, buffer);
        return true;
    } else {
        printf("-1\n");
        return false;
    }
}

// -----------------------------------------------------------------------------------------------
// MAIN

int main(void) {
    int n = 0;
    Veiculo *veiculos = lerCsv("/tmp/veiculos.csv", &n);

    HashReserva hash;
    hash_init(&hash);

    int id;
    while (scanf("%d", &id) == 1 && id != -1) {
        for (int i = 0; i < n; i++) {
            if (veiculos[i].id == id) {
                inserir(&hash, veiculos[i]);
                break;
            }
        }
    }

    char modelo[DEFAULT];
    while (scanf(" %[^\n]", modelo) == 1 && strcmp(modelo, "FIM") != 0) {
        pesquisar(&hash, modelo);
    }

    free(veiculos);
    return 0;
}
