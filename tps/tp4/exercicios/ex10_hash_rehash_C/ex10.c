#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <strings.h>

#define DEFAULT 1024
#define TAM_TAB 83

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
    int ordemSelecao;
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
    fgets(linha, sizeof(linha), arquivo); // Descarta cabeçalho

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

// TABELA HASH DIRETA COM REHASH =================================================================

typedef struct {
    Veiculo veiculo;
    bool ocupado;
} CelulaHash;

typedef struct {
    CelulaHash tabela[TAM_TAB];
    int tamTab;
} HashRehash;

void hash_init(HashRehash *h) {
    h->tamTab = TAM_TAB;
    for (int i = 0; i < TAM_TAB; i++) {
        h->tabela[i].ocupado = false;
    }
}

static int ascii_modelo(const char *modelo) {
    int soma = 0;
    for (int i = 0; modelo[i] != '\0'; i++) {
        soma += (unsigned char)modelo[i];
    }
    return soma;
}

static int hash1(const char *modelo, int tamTab) {
    return ascii_modelo(modelo) % tamTab;
}

static int hash2(const char *modelo, int tamTab) {
    return (ascii_modelo(modelo) + 1) % tamTab;
}

static int buscar_posicao(const HashRehash *h, const char *modelo) {
    int p1 = hash1(modelo, h->tamTab);
    if (h->tabela[p1].ocupado && strcmp(h->tabela[p1].veiculo.modelo, modelo) == 0) {
        return p1;
    }

    int p2 = hash2(modelo, h->tamTab);
    if (h->tabela[p2].ocupado && strcmp(h->tabela[p2].veiculo.modelo, modelo) == 0) {
        return p2;
    }

    return -1;
}

bool hash_inserir(HashRehash *h, Veiculo v) {
    if (!h) return false;

    // Evita inserir chave duplicada
    if (buscar_posicao(h, v.modelo) != -1) {
        return false;
    }

    int p1 = hash1(v.modelo, h->tamTab);
    if (!h->tabela[p1].ocupado) {
        h->tabela[p1].veiculo = v;
        h->tabela[p1].ocupado = true;
        return true;
    }

    int p2 = hash2(v.modelo, h->tamTab);
    if (!h->tabela[p2].ocupado) {
        h->tabela[p2].veiculo = v;
        h->tabela[p2].ocupado = true;
        return true;
    }

    printf("%s\n", v.modelo);
    return false;
}

void hash_pesquisar(const HashRehash *h, const char *modelo) {
    int pos = buscar_posicao(h, modelo);
    if (pos != -1) {
        char buffer[DEFAULT];
        formatVeiculo(h->tabela[pos].veiculo, buffer);
        printf("%d %s\n", pos, buffer);
    } else {
        printf("-1\n");
    }
}

// -----------------------------------------------------------------------------------------------
// MAIN

int main(void) {
    int n = 0;
    Veiculo *veiculos = lerCsv("/tmp/veiculos.csv", &n);

    HashRehash hash;
    hash_init(&hash);

    int id;
    while (scanf("%d", &id) == 1 && id != -1) {
        for (int i = 0; i < n; i++) {
            if (veiculos[i].id == id) {
                hash_inserir(&hash, veiculos[i]);
                break;
            }
        }
    }

    char modelo[DEFAULT];
    while (scanf(" %[^\n]", modelo) == 1 && strcmp(modelo, "FIM") != 0) {
        hash_pesquisar(&hash, modelo);
    }

    free(veiculos);
    return 0;
}
