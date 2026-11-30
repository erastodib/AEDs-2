#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#define DEFAULT 1024

// CLASSE DATA ===================================================================================

typedef struct {
	int dia;
	int mes;
	int ano;
} Data;

Data parseData(char *str) {
	Data data;
	char *parte;

	parte = strtok(str, "-");
	data.ano = atoi(parte);

	parte = strtok(NULL, "-");
	data.mes = atoi(parte);

	parte = strtok(NULL, "-");
	data.dia = atoi(parte);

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
} Veiculo;

Veiculo *parseVeiculo(char *str) {
	Veiculo *v = (Veiculo *)malloc(sizeof(Veiculo));
	char *parte;

	parte = strtok(str, ",");
	v->id = atoi(parte);

	parte = strtok(NULL, ",");
	strcpy(v->marca, parte);

	parte = strtok(NULL, ",");
	strcpy(v->modelo, parte);

	parte = strtok(NULL, ",");
	v->ano = atoi(parte);

	parte = strtok(NULL, ",");
	strcpy(v->categoria, parte);

	parte = strtok(NULL, ",");
	strcpy(v->combustivel, parte);

	parte = strtok(NULL, ",");
	v->cilindros = atoi(parte);

	parte = strtok(NULL, ",");
	v->cilindrada = atof(parte);

	parte = strtok(NULL, ",");
	strcpy(v->transmissao, parte);

	parte = strtok(NULL, ",");
	strcpy(v->tracao, parte);

	parte = strtok(NULL, ",");
	v->consumoCidade = atof(parte);

	parte = strtok(NULL, ",");
	v->consumoEstrada = atof(parte);

	parte = strtok(NULL, ",");
	v->co2 = atof(parte);

	parte = strtok(NULL, ",");
	v->turbo = strcmp(parte, "true") == 0;

	parte = strtok(NULL, ",");
	v->dataRegistro = parseData(parte);

	return v;
}

void formatVeiculo(Veiculo v, char *buffer) {
	char data[20];
	char combustivel[DEFAULT];

	formatData(v.dataRegistro, data);

	strcpy(combustivel, v.combustivel);

	for (int i = 0; combustivel[i] != '\0'; i++) {
		if (combustivel[i] == ';')
			combustivel[i] = ',';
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

// CSV =============================================================================================

Veiculo *lerCsv(char *caminhoArquivo, int *n) {
	FILE *arquivo;
	Veiculo *array;
	char linha[1024];
	int cap = 10;

	arquivo = fopen(caminhoArquivo, "r");

	if (arquivo == NULL) {
		*n = 0;
		return NULL;
	}

	array = (Veiculo *)malloc(cap * sizeof(Veiculo));

	fgets(linha, sizeof(linha), arquivo);

	*n = 0;

	while (fgets(linha, sizeof(linha), arquivo) != NULL) {
		if (*n == cap) {
			cap *= 2;
			array = (Veiculo *)realloc(array, cap * sizeof(Veiculo));
		}

		Veiculo *v = parseVeiculo(linha);

		array[*n] = *v;
		(*n)++;

		free(v);
	}

	fclose(arquivo);

	return array;
}

// IMPLEMENTACAO AVL ===============================================================================

typedef struct No {
	Veiculo veiculo;
	struct No *esq;
	struct No *dir;
	int lvl; // altura: NULL = -1, folha = 0
} No;

// Prototipos das funcoes
No* newNo(Veiculo veiculo);
int getLvl(No* n);
void setLvl(No* n);
int getFB(No* n);
No* rotacionarEsq(No* n);
No* rotacionarDir(No* n);
No* balancear(No* n);
No* inserir(Veiculo x, No* n);
bool pesquisar(char* modelo, No* n);
void emOrdem(No* n);
void liberarArvore(No* n);

//-------------------------------------------------------------------------------------------------
// MAIN

int main() {
	int n;
	int id;

	Veiculo *veiculos = lerCsv("/tmp/veiculos.csv", &n);
	No* raiz = NULL;

	// Popular arvore de acordo com a entrada de pub.in
	do {
		scanf("%d", &id);

		if (id != -1) {
			for (int i = 0; i < n; i++) {
				if (veiculos[i].id == id) {
					raiz = inserir(veiculos[i], raiz);
					break;
				}
			}
		}
	} while (id != -1);

	getchar(); // limpar buffer

	// Pesquisar na arvore de acordo com a entrada de pub.in
	char modelo[64];
	bool tmp;

	while (scanf(" %[^\n]", modelo) == 1 && strcmp(modelo, "FIM") != 0) {
		tmp = pesquisar(modelo, raiz);
	}

	// Imprime os itens da arvore por caminhamento em ordem
	emOrdem(raiz);

	liberarArvore(raiz);
	free(veiculos);
	return 0;
}

//-------------------------------------------------------------------------------------------------

No* newNo(Veiculo veiculo) {
	No *novoNo = (No*)malloc(sizeof(No));
	novoNo->veiculo = veiculo;
	novoNo->esq = novoNo->dir = NULL;
	novoNo->lvl = 0;

	return novoNo;
}

int getLvl(No* n) {
	return (n == NULL) ? -1 : n->lvl;
}

void setLvl(No* n) {
	if (n != NULL) {
		int esqLvl = getLvl(n->esq);
		int dirLvl = getLvl(n->dir);
		n->lvl = 1 + (esqLvl > dirLvl ? esqLvl : dirLvl);
	}
}

// FB = altura(dir) - altura(esq)
int getFB(No* n) {
	return (n == NULL) ? 0 : getLvl(n->dir) - getLvl(n->esq);
}

No* rotacionarEsq(No* n) {
	No* nDir = n->dir;
	No* nDirEsq = nDir->esq;

	nDir->esq = n;
	n->dir = nDirEsq;

	setLvl(n);
	setLvl(nDir);

	return nDir;
}

No* rotacionarDir(No* n) {
	No* nEsq = n->esq;
	No* nEsqDir = nEsq->dir;

	nEsq->dir = n;
	n->esq = nEsqDir;

	setLvl(n);
	setLvl(nEsq);

	return nEsq;
}

No* balancear(No* n) {
	if (n == NULL) return NULL;

	int fb = getFB(n);

	if (fb > 1) { // desbalanceada a direita
		if (getFB(n->dir) < 0) // dir-esq
			n->dir = rotacionarDir(n->dir);

		n = rotacionarEsq(n);
	} else if (fb < -1) { // desbalanceada a esquerda
		if (getFB(n->esq) > 0) // esq-dir
			n->esq = rotacionarEsq(n->esq);

		n = rotacionarDir(n);
	} else {
		setLvl(n);
	}

	return n;
}

// INSERIR retornando ponteiro atualizado
No* inserir(Veiculo x, No* n) {
	if (n == NULL) return newNo(x);

	int comp = strcmp(x.modelo, n->veiculo.modelo);

	if (comp < 0)
		n->esq = inserir(x, n->esq);
	else if (comp > 0)
		n->dir = inserir(x, n->dir);

	// A logica ignora elementos duplicados, como pedido no enunciado

	return balancear(n);
}

bool pesquisar(char* modelo, No* n) {
	printf("raiz ");

	while (n != NULL) {
		int comp = strcmp(modelo, n->veiculo.modelo);

		if (comp == 0) {
			printf("SIM\n");
			return true;
		} else if (comp < 0) {
			n = n->esq;
			printf("esq ");
		} else {
			n = n->dir;
			printf("dir ");
		}
	}

	printf("NAO\n");
	return false;
}

// CAMINHAMENTO EM ORDEM
void emOrdem(No* n) {
	if (n != NULL) {
		char buffer[DEFAULT];

		emOrdem(n->esq);

		formatVeiculo(n->veiculo, buffer);
		printf("%s\n", buffer);

		emOrdem(n->dir);
	}
}

void liberarArvore(No* n) {
	if (n != NULL) {
		liberarArvore(n->esq);
		liberarArvore(n->dir);
		free(n);
	}
}
