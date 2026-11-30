#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int *tabela;
    bool *ocupado;
    int tamTab;
} HashRehashSimples;

int hash1_int(int chave, int tamTab) {
    int r = chave % tamTab;
    return (r < 0) ? r + tamTab : r;
}

int hash2_int(int chave, int tamTab) {
    return hash1_int(chave + 1, tamTab);
}

void inicializar_rehash(HashRehashSimples *h, int tamTab) {
    h->tamTab = tamTab;
    h->tabela = (int *)malloc(tamTab * sizeof(int));
    h->ocupado = (bool *)malloc(tamTab * sizeof(bool));

    for (int i = 0; i < tamTab; i++) {
        h->tabela[i] = 0;
        h->ocupado[i] = false;
    }
}

void destruir_rehash(HashRehashSimples *h) {
    free(h->tabela);
    free(h->ocupado);
    h->tabela = NULL;
    h->ocupado = NULL;
}

int buscar_posicao_rehash(const HashRehashSimples *h, int chave) {
    int p1 = hash1_int(chave, h->tamTab);
    if (h->ocupado[p1] && h->tabela[p1] == chave) {
        return p1;
    }

    int p2 = hash2_int(chave, h->tamTab);
    if (h->ocupado[p2] && h->tabela[p2] == chave) {
        return p2;
    }

    return -1;
}

bool inserir_rehash(HashRehashSimples *h, int chave) {
    if (buscar_posicao_rehash(h, chave) != -1) {
        printf("Chave %d ja existe (ignorado).\n", chave);
        return false;
    }

    int p1 = hash1_int(chave, h->tamTab);
    if (!h->ocupado[p1]) {
        h->tabela[p1] = chave;
        h->ocupado[p1] = true;
        printf("Inserido %d via hash1 na posicao %d\n", chave, p1);
        return true;
    }

    int p2 = hash2_int(chave, h->tamTab);
    if (!h->ocupado[p2]) {
        h->tabela[p2] = chave;
        h->ocupado[p2] = true;
        printf("Colisao em %d: inserido %d via hash2 na posicao %d\n", p1, chave, p2);
        return true;
    }

    printf("Colisao em hash1 (%d) e hash2 (%d): nao foi possivel inserir %d\n", p1, p2, chave);
    return false;
}

bool pesquisar_rehash(const HashRehashSimples *h, int chave) {
    int pos = buscar_posicao_rehash(h, chave);
    if (pos != -1) {
        printf("Encontrado %d na posicao %d\n", chave, pos);
        return true;
    }
    printf("Chave %d nao encontrada (-1).\n", chave);
    return false;
}

void imprimir_rehash(const HashRehashSimples *h) {
    printf("\n--- Estado da Tabela (Rehash) ---\n");
    for (int i = 0; i < h->tamTab; i++) {
        if (h->ocupado[i]) {
            printf("[%d]: %d\n", i, h->tabela[i]);
        } else {
            printf("[%d]: vazio\n", i);
        }
    }
}

int main(void) {
    HashRehashSimples h;
    inicializar_rehash(&h, 7);

    inserir_rehash(&h, 7);
    inserir_rehash(&h, 14);
    inserir_rehash(&h, 21);
    inserir_rehash(&h, 28);

    imprimir_rehash(&h);
    printf("\n");
    pesquisar_rehash(&h, 14);
    pesquisar_rehash(&h, 28);

    destruir_rehash(&h);
    return 0;
}
