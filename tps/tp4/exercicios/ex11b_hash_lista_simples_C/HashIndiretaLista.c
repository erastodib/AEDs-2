#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define DEFAULT 1024
#define TAM_TAB 31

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

// TABELA HASH INDIRETA COM LISTA ================================================================

typedef struct Celula {
    Veiculo veiculo;
    struct Celula *prox;
} Celula;

typedef struct {
    Celula *tabela[TAM_TAB];
    int tamTab;
} HashIndiretaLista;

void hash_init(HashIndiretaLista *h) {
    h->tamTab = TAM_TAB;
    for (int i = 0; i < TAM_TAB; i++) {
        h->tabela[i] = NULL;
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

Celula *newCelula(Veiculo x) {
    Celula *nova = (Celula *)malloc(sizeof(Celula));
    if (!nova) return NULL;
    nova->veiculo = x;
    nova->prox = NULL;
    return nova;
}

void inserir(HashIndiretaLista *h, Veiculo x) {
    if (!h) return;

    int pos = hashPos(x.modelo, h->tamTab);
    Celula *atual = h->tabela[pos];

    while (atual != NULL) {
        if (strcmp(atual->veiculo.modelo, x.modelo) == 0) {
            return;
        }
        atual = atual->prox;
    }

    Celula *nova = newCelula(x);
    if (!nova) return;

    if (h->tabela[pos] == NULL) {
        h->tabela[pos] = nova;
    } else {
        atual = h->tabela[pos];
        while (atual->prox != NULL) {
            atual = atual->prox;
        }
        atual->prox = nova;
    }
}

bool pesquisar(const HashIndiretaLista *h, const char *str) {
    int pos = hashPos(str, h->tamTab);
    Celula *atual = h->tabela[pos];

    while (atual != NULL) {
        if (strcmp(atual->veiculo.modelo, str) == 0) {
            char buffer[DEFAULT];
            formatVeiculo(atual->veiculo, buffer);
            printf("%d %s\n", pos, buffer);
            return true;
        }
        atual = atual->prox;
    }

    printf("-1\n");
    return false;
}

void liberarHash(HashIndiretaLista *h) {
    if (!h) return;
    for (int i = 0; i < h->tamTab; i++) {
        Celula *atual = h->tabela[i];
        while (atual != NULL) {
            Celula *prox = atual->prox;
            free(atual);
            atual = prox;
        }
        h->tabela[i] = NULL;
    }
}

// -----------------------------------------------------------------------------------------------
// MAIN

int main(void) {
    int n = 0;
    Veiculo *veiculos = lerCsv("/tmp/veiculos.csv", &n);

    HashIndiretaLista hash;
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

    liberarHash(&hash);
    free(veiculos);
    return 0;
}
