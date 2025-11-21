#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 11

#define VAZIO 0
#define OCUPADO 1
#define EXCLUIDO 2

// Representa um item da tabela hash: dado + status (vazio, ocupado ou excluido)
struct itemHash {
	int dado;
	int status;		// 0 = vazio, 1 = ocupado, 2 = excluido
};

// Acessa as duas tabelas hash T1 e T2
struct tabHash {
	struct itemHash* T1;
	struct itemHash* T2;
};

// Aloca as duas tabelas T1 e T2
struct tabHash* criarHash() {
	struct tabHash* th = malloc(sizeof(struct tabHash));
	th->T1 = malloc(M * sizeof(struct itemHash));
	th->T2 = malloc(M * sizeof(struct itemHash));

	for( int i = 0; i < M; i++ ) {
		th->T1[i].dado = 0;
		th->T1[i].status = VAZIO;

		th->T2[i].dado = 0;
		th->T2[i].status = VAZIO;
	}

	return th;
}

// Função Hash: Tabela 1
int h1(int k) {
	return k % M;
}

// Função Hash: Tabela 2
int h2(int k) {

	float a = k * 0.9;
	int   b = (int) a;
	int   c = (int) (M * (a - b));

	return c;
}

// Busca uma chave na tabela hash
int* buscaHash(struct tabHash* th, int k) {
	int i = h1(k);

	if( th->T1[i].status == VAZIO )	
		return NULL;

	if( th->T1[i].dado == k ) 
		return &(th->T1[i].dado);		

	int i2 = h2(k);
	if( th->T2[i2].status == VAZIO ) 
		return NULL;
	
	if( th->T2[i2].dado == k ) 
		return &(th->T2[i2].dado);

	return NULL;
}

// insere uma chave na tabela hash
void inserirHash(struct tabHash* th, int k) {	
	if( buscaHash(th, k) != NULL )	// chave já existe
		return;					    // não faz nada

	int i = h1(k);
	if( th->T1[i].status == VAZIO || th->T1[i].status == EXCLUIDO ) {
		th->T1[i].dado = k;
		th->T1[i].status = OCUPADO;
	}
	else {				
		int ki = th->T1[i].dado;
		int i2 = h2(ki);
		th->T2[i2].dado = ki;
		th->T2[i2].status = OCUPADO;

		th->T1[i].dado = k;
	}
}

// Remove uma chave da tabela hash
void removerHash(struct tabHash* th, int k) {	
	if( buscaHash(th, k) == NULL ) 	// chave não existe 
		return;					    // não faz nada

	// Faz inicialmente a busca em T2, se encontrou, marca a posição como vazia
	int i2 = h2(k);
	if( th->T2[i2].status == OCUPADO && th->T2[i2].dado == k ) {
		th->T2[i2].status = VAZIO;
		return;
	}

	// Se não está em T2 procura em T1, se encontrou, marca como excluido.
	int i = h1(k);
	if( th->T1[i].status == OCUPADO && th->T1[i].dado == k) {
		th->T1[i].status = EXCLUIDO;
	}
}

// Imprime a saída conforme a especficação do problema
void imprimeSaida(struct tabHash* th) {
	struct  {
		int dado;
		char tabela[3];
		int pos;
	} saida[2*M];

	int is = 0;	// indice de saida

	// carrega o vetor de saída com os dados encontrados nas tabelas
	for( int i = 0; i < M; i++ ) {

		if( th->T1[i].status == OCUPADO) {
		// insere em ordem na tabela de saida
			int it = is;	// indice temp
			while( it > 0 && th->T1[i].dado < saida[it - 1].dado ) {
				saida[it] = saida[it - 1];
				it--;
			}
			saida[it].dado = th->T1[i].dado;
			strcpy(saida[it].tabela,"T1");
			saida[it].pos = i;
			is++;
		}

		if( th->T2[i].status == OCUPADO) {
			int it = is;
			while( it > 0 && th->T2[i].dado < saida[it - 1].dado ) {
				saida[it] = saida[it - 1];
				it--;
			}
			saida[it].dado = th->T2[i].dado;
			strcpy(saida[it].tabela,"T2");
			saida[it].pos = i;
			is++;
		}
	}

	// apresenta a saída em tela
	for( int i = 0; i < is; i++ ) {
		printf("%d,%s,%d\n", saida[i].dado, saida[i].tabela, saida[i].pos);
	}
	
}

int main() {

	struct tabHash* th = criarHash();

	char op;
	int dado;

	// Ler os dados de entrada para inserir na arvore
	while( scanf(" %c%d", &op, &dado) == 2 ) {

		if( op == 'i') {
			inserirHash(th, dado);
		} else if( op == 'r') {
			removerHash(th, dado);
		}
 	}

	imprimeSaida(th);

	return 0;
}
