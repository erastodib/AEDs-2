#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int *tabela;
    bool *ocupado;
    int tamTab;
    int tamReserva;
    int numReserva;
} HashReservaSimples;

int hash_int(int chave, int tamTab) {
    int r = chave % tamTab;
    return (r < 0) ? r + tamTab : r;
}

void inicializar_reserva(HashReservaSimples *h, int tamTab, int tamReserva) {
    int total = tamTab + tamReserva;
    h->tamTab = tamTab;
    h->tamReserva = tamReserva;
    h->numReserva = 0;
    h->tabela = (int *)malloc(total * sizeof(int));
    h->ocupado = (bool *)malloc(total * sizeof(bool));

    for (int i = 0; i < total; i++) {
        h->tabela[i] = 0;
        h->ocupado[i] = false;
    }
}

void destruir_reserva(HashReservaSimples *h) {
    free(h->tabela);
    free(h->ocupado);
    h->tabela = NULL;
    h->ocupado = NULL;
}

int buscar_posicao_reserva(const HashReservaSimples *h, int chave) {
    int pos = hash_int(chave, h->tamTab);

    if (h->ocupado[pos] && h->tabela[pos] == chave) {
        return pos;
    }

    for (int i = 0; i < h->numReserva; i++) {
        int posReserva = h->tamTab + i;
        if (h->ocupado[posReserva] && h->tabela[posReserva] == chave) {
            return posReserva;
        }
    }

    return -1;
}

bool inserir_reserva(HashReservaSimples *h, int chave) {
    if (buscar_posicao_reserva(h, chave) != -1) {
        printf("Chave %d ja existe (ignorado).\n", chave);
        return false;
    }

    int pos = hash_int(chave, h->tamTab);

    if (!h->ocupado[pos]) {
        h->tabela[pos] = chave;
        h->ocupado[pos] = true;
        printf("Inserido %d na posicao principal %d\n", chave, pos);
        return true;
    }

    if (h->numReserva < h->tamReserva) {
        int posReserva = h->tamTab + h->numReserva;
        h->tabela[posReserva] = chave;
        h->ocupado[posReserva] = true;
        h->numReserva++;
        printf("Colisao em %d: inserido %d na reserva (indice %d)\n", chave, pos, posReserva);
        return true;
    }

    printf("Sem espaco para inserir %d (area de reserva cheia).\n", chave);
    return false;
}

bool pesquisar_reserva(const HashReservaSimples *h, int chave) {
    int pos = buscar_posicao_reserva(h, chave);
    if (pos != -1) {
        printf("Encontrado %d no indice %d\n", chave, pos);
        return true;
    }
    printf("Chave %d nao encontrada (-1).\n", chave);
    return false;
}

void imprimir_reserva(const HashReservaSimples *h) {
    int total = h->tamTab + h->tamReserva;
    printf("\n--- Estado da Tabela (Principal + Reserva) ---\n");
    for (int i = 0; i < total; i++) {
        const char *area = (i < h->tamTab) ? "Principal" : "Reserva  ";
        if (h->ocupado[i]) {
            printf("[%d] (%s): %d\n", i, area, h->tabela[i]);
        } else {
            printf("[%d] (%s): vazio\n", i, area);
        }
    }
}

int main(void) {
    HashReservaSimples h;
    inicializar_reserva(&h, 7, 3);

    inserir_reserva(&h, 10);
    inserir_reserva(&h, 17);
    inserir_reserva(&h, 24);
    inserir_reserva(&h, 5);
    inserir_reserva(&h, 31);
    inserir_reserva(&h, 38);

    imprimir_reserva(&h);
    printf("\n");
    pesquisar_reserva(&h, 24);
    pesquisar_reserva(&h, 99);

    destruir_reserva(&h);
    return 0;
}
