#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <strings.h>
#define DEFAULT 1024

// CLASSE DATA ===================================================================================

typedef struct{

	int dia;
	int mes;
	int ano;

} Data;

Data parseData(char *str){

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

void formatData(Data d, char *buffer){
	sprintf(buffer, "%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

// CLASSE VEICULO ===================================================================================

typedef struct{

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

Veiculo *parseVeiculo(char *str){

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

void formatVeiculo(Veiculo v, char *buffer){

	char data[20];
	char combustivel[DEFAULT];

	formatData(v.dataRegistro, data);

	strcpy(combustivel, v.combustivel);

	for (int i = 0; combustivel[i] != '\0'; i++){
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
//CSV

Veiculo *lerCsv(char *caminhoArquivo, int *n){

	FILE *arquivo;
	Veiculo *array;
	char linha[1024];
	int cap = 10;

	arquivo = fopen(caminhoArquivo, "r");

	if (arquivo == NULL){

		*n = 0;
		return NULL;
	}

	array = (Veiculo *)malloc(cap * sizeof(Veiculo));

	fgets(linha, sizeof(linha), arquivo);

	*n = 0;

	while (fgets(linha, sizeof(linha), arquivo) != NULL){

		if (*n == cap){

			cap *= 2;

			array = (Veiculo *)realloc(
				array,
				cap * sizeof(Veiculo));
		}

		Veiculo *v = parseVeiculo(linha);

		array[*n] = *v;
		(*n)++;

		free(v);
	}

	fclose(arquivo);

	return array;
}

//IMPLEMENTAÇÃO BST

//Struct e criação da árvore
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
static No* new_No(Veiculo veiculo, bool cor, No *esq, No *dir);
void bicolor_init(Bicolor *arvore);
static void free_nos(No *n);
void bicolor_destr(Bicolor *arvore);
static No *rotacionar_esq(No *n);
static No *rotacionar_dir(No *n);
static No *rotacionar_dir_esq(No *n);
static No *rotacionar_esq_dir(No *n);
static bool eh_4_no(const No *n);
static void fragmentar(No *n);
static void balancear (Bicolor *arvore, No *bisavo, No *avo, No *pai, No *n);
bool maior(char *a, char *b);
bool menor(char *a, char *b);
static int inserir(Bicolor *arvore, char *x_modelo, No *bisavo, No *avo, No *pai, No *n);
int bicolor_inserir(Bicolor *arvore, char *x);
bool pesquisar(char* modelo, const Bicolor *arvore);
static void em_ordem(const No* n);
static void bicolor_emordem(const Bicolor *arvore);

//-------------------------------------------------------------------------------------------------
//MAIN

int main(){

        int n;
        int id;

        Veiculo *veiculos = lerCsv("/tmp/veiculos.csv", &n);
	No* raiz = NULL; //Criar árvore vazia
	

	// Popular árvore de acordo com a entrada de pub.in
        do{
                scanf("%d", &id);

                if(id != -1){
                        for (int i = 0; i < n; i++){
                                if (veiculos[i].id  == id){
                                        raiz = inserir(veiculos[i], raiz);
                                        break;
                                }
                        }
                }

        } while (id != -1);

	getchar(); //limpar buffer
	
	// Pesquisar na árvore de acordo com a entrada de pub.in
	
	char modelo[64];
	bool tmp;

	while (scanf(" %[^\n]", modelo) == 1 && strcmp(modelo, "FIM") != 0)
		tmp = pesquisar(modelo, raiz);	 

	// Imprime os itens da árvore por caminhamento em ordem
	emOrdem(raiz);

        free(veiculos);
}


//-------------------------------------------------------------------------------------------------

static bool eh_vermelho(const No *n){
        return n != NULL && n->cor;
}

static No* new_No(Veiculo veiculo, bool cor, No *esq, No *dir){
	No *novoNo = (No*)malloc(sizeof(No));

	if (!veiculo) return NULL;

	no->veiculo = veiculo;
	no->cor = cor;
	no->esq = esq;
	no->dir = dir;

	return novoNo;
}

void bicolor_init(Bicolor *arvore){
	if (arvore) arvore->raiz = NULL;
}

static void free_nos(No *n){
	if (!n) return;

	free_nos(n->esq);
	free_nos(n->dir);
	free(n);
}

void bicolor_destr(Bicolor *arvore){
	if (arvore){
		free_nos(arvore->raiz);
		arvore->raiz = NULL;
	}
}

// ROTACOES

static No *rotacionar_esq(No *n){
	No *filho = n->dir;
	n->dir = filho->esq;
	filho->esq = n;

	return filho;
}

static No *rotacionar_dir(No *n){
	No *filho = n->esq;
	n->esq = filho->dir;
	filho->dir = n;

	return filho;
}

static No *rotacionar_dir_esq(No *n){
	n->dir = rotacionar_dir(n->dir);
	
	return rotacionar_esq(n);
}

static No *rotacionar_esq_dir(No *n){
	n->esq = rotacionar_esq(n->esq);

	return rotacionar_dir(n);
}

static bool eh_4_no(const No *n) {
	return n && n->esq && n->dir && n->esq->cor && n->dir->cor;
}

static void fragmentar(No *n){
	n->cor = true;
	n->esq->cor = false;
	n->dir->cor = false;
}

// BALANCEAR
static void balancear (Bicolor *arvore, No *bisavo, No *avo, No *pai, No *n){

	if (!bisavo || !avo || !n) return;

	if (maior(pai->veiculo.modelo, avo->veiculo.modelo))
		avo = (maior(n->veiculo.modelo, pai->veiculo.modelo)) ? rotacionar_esq(avo) : rotacionar_dir_esq(avo);
	else
		avo = (menor(n->veiculo.modelo, pai->veiculo.modelo)) ? rotacionar_dir(avo) : rotacionar_esq_dir(avo);

	if (!bisavo)
		arvore->raiz = avo;
	else if (menor(avo->veiculo.modelo, bisavo->veiculo.modelo))
		bisavo->esq = avo;
	else
		bisavo->dir = avo;

	avo->cor = false;
	if (avo->esq)
		avo->esq->cor = true;
	if (avo->dir)
		avo->dir->cor = true;
}



bool maior(char *a, char *b){
	if (strcmp(a, b) > 0) return true;
	else return false;
}

bool menor(char *a, char *b){
	return !maior(a, b)
}

static int inserir(Bicolor *arvore, char *x_modelo, No *bisavo, No *avo, No *pai, No *n){
	if (!n) {
        No *criado = new_No(x, true, NULL, NULL);
        if (!criado) {
            return 0;
        }

        if (menor(x_modelo, pai->veiculo.modelo))
            pai->esq = criado;
        else 
            pai->dir = criado;
       

        if (pai->cor) {
            balancear(arvore, bisavo, avo, pai, criado);
        }
        return 1;
    }

    if (eh_4_no(n)) {
        fragmentar(n);
        if (n == arvore->raiz)
            n->cor = false;
       	else if (pai && pai->cor) {
            balancear(arvore, bisavo, avo, pai, n);
        }
    }

    if (menor(x_modelo, n->veiculo.modelo))
        return inserir(arvore, x_modelo, avo, pai, n, n->esq);
    else if (maior(x_modelo, n->veiculo.modelo))
        return inserir(arvore, x_modelo, avo, pai, n, n->dir);
    else 
        return 0; // duplicado
}

int bicolor_inserir(Bicolor *arvore, char *x) {
    if (!arvore) {
        return 0;
    }

    if (!arvore->raiz) {
        arvore->raiz = new_No(x, false, NULL, NULL);
        return arvore->raiz != NULL;
    }

    int ok = inserir(arvore, x, NULL, NULL, NULL, arvore->raiz);
    if (arvore->raiz) {
        arvore->raiz->cor = false;
    }
    return ok;
}

bool pesquisar(char* modelo, const Bicolor *arvore){

	printf("raiz ");
	if (!arvore) return false;

	No *n = arvore->raiz;

	while (n){

		int comp = strcmp(modelo, n->veiculo.modelo);

		if (comp == 0){
			printf("SIM\n");
			return true;
		} else if (comp < 0){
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
static void em_ordem(const No* n){
	if (n){
		char buffer[DEFAULT];

		em_ordem(n->esq);

		formatVeiculo(n->veiculo, buffer);
		printf("%s\n", buffer);

		em_ordem(n->dir);
	}
}

static void bicolor_emordem(const Bicolor *arvore){
	if (arvore) em_ordem(arvore->raiz);
}
