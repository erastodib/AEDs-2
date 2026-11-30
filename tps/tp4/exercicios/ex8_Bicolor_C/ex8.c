#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <strings.h>

#define DEFAULT 1024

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

// CLASSE VEICULO ===================================================================================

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

// CSV ==============================================================================================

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
    // Descarta cabeçalho se existir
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

// IMPLEMENTAÇÃO ÁRVORE BICOLOR (RED-BLACK) =======================================================

typedef struct No {
    Veiculo veiculo;
    bool cor; // true = VERMELHO, false = PRETO
    struct No *esq;
    struct No *dir;
} No;

typedef struct {
    No *raiz;
} Bicolor;

// Protótipos das funções
static bool eh_vermelho(const No *n);
static No *new_No(Veiculo veiculo, bool cor, No *esq, No *dir);
void bicolor_init(Bicolor *arvore);
static void free_nos(No *n);
void bicolor_destr(Bicolor *arvore);
static No *rotacionar_esq(No *n);
static No *rotacionar_dir(No *n);
static No *rotacionar_dir_esq(No *n);
static No *rotacionar_esq_dir(No *n);
static bool eh_4_no(const No *n);
static void fragmentar(No *n);
static void balancear(Bicolor *arvore, No *bisavo, No *avo, No *pai, No *n);
bool maior(const char *a, const char *b);
bool menor(const char *a, const char *b);
static int inserir(Bicolor *arvore, Veiculo x, No *bisavo, No *avo, No *pai, No *n);
int bicolor_inserir(Bicolor *arvore, Veiculo x);
bool pesquisar(const char *modelo, const Bicolor *arvore);
static void em_ordem(const No *n);
static void bicolor_emordem(const Bicolor *arvore);

// --------------------------------------------------------------------------------------------------
// MAIN

int main(void) {
    int n = 0;
    Veiculo *veiculos = lerCsv("/tmp/veiculos.csv", &n);

    Bicolor arvore;
    bicolor_init(&arvore);

    int id;
    while (scanf("%d", &id) == 1 && id != -1) {
        for (int i = 0; i < n; i++) {
            if (veiculos[i].id == id) {
                bicolor_inserir(&arvore, veiculos[i]);
                break;
            }
        }
    }

    char modelo[DEFAULT];
    while (scanf(" %[^\n]", modelo) == 1 && strcmp(modelo, "FIM") != 0) {
        pesquisar(modelo, &arvore);
    }

    bicolor_emordem(&arvore);

    bicolor_destr(&arvore);
    free(veiculos);
    return 0;
}

// --------------------------------------------------------------------------------------------------

static bool eh_vermelho(const No *n) {
    return n != NULL && n->cor;
}

static No *new_No(Veiculo veiculo, bool cor, No *esq, No *dir) {
    No *novoNo = (No *)malloc(sizeof(No));
    if (!novoNo) return NULL;

    novoNo->veiculo = veiculo;
    novoNo->cor = cor;
    novoNo->esq = esq;
    novoNo->dir = dir;

    return novoNo;
}

void bicolor_init(Bicolor *arvore) {
    if (arvore) {
        arvore->raiz = NULL;
    }
}

static void free_nos(No *n) {
    if (!n) return;

    free_nos(n->esq);
    free_nos(n->dir);
    free(n);
}

void bicolor_destr(Bicolor *arvore) {
    if (arvore) {
        free_nos(arvore->raiz);
        arvore->raiz = NULL;
    }
}

// ROTAÇÕES

static No *rotacionar_esq(No *n) {
    No *filho = n->dir;
    n->dir = filho->esq;
    filho->esq = n;
    return filho;
}

static No *rotacionar_dir(No *n) {
    No *filho = n->esq;
    n->esq = filho->dir;
    filho->dir = n;
    return filho;
}

static No *rotacionar_dir_esq(No *n) {
    n->dir = rotacionar_dir(n->dir);
    return rotacionar_esq(n);
}

static No *rotacionar_esq_dir(No *n) {
    n->esq = rotacionar_esq(n->esq);
    return rotacionar_dir(n);
}

static bool eh_4_no(const No *n) {
    return n != NULL && eh_vermelho(n->esq) && eh_vermelho(n->dir);
}

static void fragmentar(No *n) {
    if (!n || !n->esq || !n->dir) return;
    n->cor = true;
    n->esq->cor = false;
    n->dir->cor = false;
}

// BALANCEAR

static void balancear(Bicolor *arvore, No *bisavo, No *avo, No *pai, No *n) {
    if (!arvore || !avo || !pai || !n) return;
    if (!pai->cor) return;

    No *subarvore = NULL;

    if (maior(pai->veiculo.modelo, avo->veiculo.modelo)) {
        if (maior(n->veiculo.modelo, pai->veiculo.modelo)) {
            subarvore = rotacionar_esq(avo);
        } else {
            subarvore = rotacionar_dir_esq(avo);
        }
    } else {
        if (menor(n->veiculo.modelo, pai->veiculo.modelo)) {
            subarvore = rotacionar_dir(avo);
        } else {
            subarvore = rotacionar_esq_dir(avo);
        }
    }

    if (!bisavo) {
        arvore->raiz = subarvore;
    } else if (menor(subarvore->veiculo.modelo, bisavo->veiculo.modelo)) {
        bisavo->esq = subarvore;
    } else {
        bisavo->dir = subarvore;
    }

    subarvore->cor = false;
    if (subarvore->esq) subarvore->esq->cor = true;
    if (subarvore->dir) subarvore->dir->cor = true;
}

bool maior(const char *a, const char *b) {
    return strcmp(a, b) > 0;
}

bool menor(const char *a, const char *b) {
    return strcmp(a, b) < 0;
}

static int inserir(Bicolor *arvore, Veiculo x, No *bisavo, No *avo, No *pai, No *n) {
    if (!n) {
        No *criado = new_No(x, true, NULL, NULL);
        if (!criado) return 0;

        if (!pai) {
            arvore->raiz = criado;
        } else if (menor(x.modelo, pai->veiculo.modelo)) {
            pai->esq = criado;
        } else {
            pai->dir = criado;
        }

        if (pai && pai->cor) {
            balancear(arvore, bisavo, avo, pai, criado);
        }
        return 1;
    }

    if (eh_4_no(n)) {
        fragmentar(n);
        if (n == arvore->raiz) {
            n->cor = false;
        } else if (pai && pai->cor) {
            balancear(arvore, bisavo, avo, pai, n);
        }
    }

    if (menor(x.modelo, n->veiculo.modelo)) {
        return inserir(arvore, x, avo, pai, n, n->esq);
    } else if (maior(x.modelo, n->veiculo.modelo)) {
        return inserir(arvore, x, avo, pai, n, n->dir);
    } else {
        return 0; // Chave duplicada não é inserida
    }
}

int bicolor_inserir(Bicolor *arvore, Veiculo x) {
    if (!arvore) return 0;

    if (!arvore->raiz) {
        arvore->raiz = new_No(x, false, NULL, NULL);
        return arvore->raiz != NULL ? 1 : 0;
    }

    int ok = inserir(arvore, x, NULL, NULL, NULL, arvore->raiz);
    if (arvore->raiz) {
        arvore->raiz->cor = false;
    }
    return ok;
}

bool pesquisar(const char *modelo, const Bicolor *arvore) {
    printf("raiz");
    if (!arvore || !arvore->raiz) {
        printf(" NAO\n");
        return false;
    }

    No *n = arvore->raiz;
    while (n) {
        int comp = strcmp(modelo, n->veiculo.modelo);
        if (comp == 0) {
            printf(" SIM\n");
            return true;
        } else if (comp < 0) {
            printf(" esq");
            n = n->esq;
        } else {
            printf(" dir");
            n = n->dir;
        }
    }

    printf(" NAO\n");
    return false;
}

// CAMINHAMENTO EM ORDEM

static void em_ordem(const No *n) {
    if (n) {
        char buffer[DEFAULT];

        em_ordem(n->esq);

        formatVeiculo(n->veiculo, buffer);
        printf("%s\n", buffer);

        em_ordem(n->dir);
    }
}

static void bicolor_emordem(const Bicolor *arvore) {
    if (arvore) {
        em_ordem(arvore->raiz);
    }
}
