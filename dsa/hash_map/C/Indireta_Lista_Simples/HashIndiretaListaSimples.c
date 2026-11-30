#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Celula {
    int valor;
    struct Celula *prox;
} Celula;

typedef struct {
    Celula **tabela;
    int tamTab;
} HashIndiretaListaSimples;

int hash_lista_int(int chave, int tamTab) {
    int r = chave % tamTab;
    return (r < 0) ? r + tamTab : r;
}

Celula *nova_celula(int valor) {
    Celula *c = (Celula *)malloc(sizeof(Celula));
    if (c == NULL) {
        return NULL;
    }
    c->valor = valor;
    c->prox = NULL;
    return c;
}

void inicializar_lista(HashIndiretaListaSimples *h, int tamTab) {
    h->tamTab = tamTab;
    h->tabela = (Celula **)malloc(tamTab * sizeof(Celula *));
    for (int i = 0; i < tamTab; i++) {
        h->tabela[i] = NULL;
    }
}

void destruir_lista(HashIndiretaListaSimples *h) {
    for (int i = 0; i < h->tamTab; i++) {
        Celula *atual = h->tabela[i];
        while (atual != NULL) {
            Celula *prox = atual->prox;
            free(atual);
            atual = prox;
        }
        h->tabela[i] = NULL;
    }
    free(h->tabela);
    h->tabela = NULL;
}

bool inserir_lista(HashIndiretaListaSimples *h, int chave) {
    int pos = hash_lista_int(chave, h->tamTab);
    Celula *atual = h->tabela[pos];

    while (atual != NULL) {
        if (atual->valor == chave) {
            printf("Chave %d ja existe na lista da posicao %d (ignorado).\n", chave, pos);
            return false;
        }
        atual = atual->prox;
    }

    Celula *nova = nova_celula(chave);
    if (nova == NULL) {
        return false;
    }

    if (h->tabela[pos] == NULL) {
        h->tabela[pos] = nova;
    } else {
        atual = h->tabela[pos];
        while (atual->prox != NULL) {
            atual = atual->prox;
        }
        atual->prox = nova;
    }

    printf("Inserido %d na lista da posicao %d\n", chave, pos);
    return true;
}

bool pesquisar_lista(const HashIndiretaListaSimples *h, int chave) {
    int pos = hash_lista_int(chave, h->tamTab);
    Celula *atual = h->tabela[pos];

    while (atual != NULL) {
        if (atual->valor == chave) {
            printf("Encontrado %d na lista da posicao %d\n", chave, pos);
            return true;
        }
        atual = atual->prox;
    }

    printf("Chave %d nao encontrada (-1).\n", chave);
    return false;
}

void imprimir_lista(const HashIndiretaListaSimples *h) {
    printf("\n--- Estado da Tabela (Hash Indireta com Lista) ---\n");
    for (int i = 0; i < h->tamTab; i++) {
        printf("[%d]: ", i);
        Celula *atual = h->tabela[i];
        if (atual == NULL) {
            printf("vazia\n");
        } else {
            while (atual != NULL) {
                printf("%d -> ", atual->valor);
                atual = atual->prox;
            }
            printf("NULL\n");
        }
    }
}

int main(void) {
    HashIndiretaListaSimples h;
    inicializar_lista(&h, 5);

    inserir_lista(&h, 10);
    inserir_lista(&h, 15);
    inserir_lista(&h, 20);
    inserir_lista(&h, 7);
    inserir_lista(&h, 12);

    imprimir_lista(&h);
    printf("\n");
    pesquisar_lista(&h, 20);
    pesquisar_lista(&h, 8);

    destruir_lista(&h);
    return 0;
}
