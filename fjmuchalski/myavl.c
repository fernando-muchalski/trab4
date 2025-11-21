#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// struct de um no da arvore
struct nodo {
	int dado;
	int alt;
	struct nodo* pai;
	struct nodo* dir;
	struct nodo* esq;	
};

// struct para uma arvore AVL
struct avl {
	struct nodo* raiz;
};

// cria uma arvore vazia
struct avl* cria_avl() {
	struct avl* avl = malloc(sizeof(struct avl));
	if( avl == NULL )
		return NULL;

	avl->raiz = NULL;
	return avl;
}

// busca um dado na arvore
struct nodo* busca(struct nodo* T, int chave) {
	if( T == NULL || chave == T->dado ) 
		return T;
	else
		if( chave < T->dado ) 
			return busca(T->esq, chave);
		else
			return busca(T->dir, chave);
}

// lista os elementos no formato "inorder" (ordem crescente)
void inorder(struct nodo* T, int nivel) {
	if( T != NULL ) {
		inorder(T->esq, nivel + 1);
		printf("%d,%d\n", T->dado, nivel);
		inorder(T->dir, nivel + 1);
	}
}

// Calcula o fator de balanceamento: (altura esquerda - altura direita)
int fat_bal(struct nodo* x) {
	if( x == NULL ) return 0;

	int he = 0;
	int hd = 0;
	if( x->esq != NULL ) he = x->esq->alt;
	if( x->dir != NULL ) hd = x->dir->alt;

	return he - hd;
}

// Retorna a maior altura entre os dois filhos
int altura_maior(struct nodo* x) {
	int he = 0;
	int hd = 0;
	if( x->esq != NULL ) he = x->esq->alt;
	if( x->dir != NULL ) hd = x->dir->alt;

	if( he > hd ) 
		return he;
	else
		return hd;
}

// Rotacao a direita
struct nodo* rotDir(struct nodo* x) {
	struct nodo* y = x->esq;
	struct nodo* z = y->dir;
	
	// faz a rotacao	
	y->dir = x; 	
	x->pai = y;
	x->esq = z; 
	if( z != NULL) z->pai = x;

	// atualiza a altura do no
	x->alt = altura_maior(x) + 1;
	y->alt = altura_maior(y) + 1;

	return y;
}

// Rotacao a esquerda
struct nodo* rotEsq(struct nodo* x) {
	struct nodo* y = x->dir;
	struct nodo* z = y->esq;
	
	// faz a rotacao
	y->esq = x; 	
	x->pai = y;
	x->dir = z; 
	if( z != NULL) z->pai = x;

	// atualiza a altura do no
	x->alt = altura_maior(x) + 1;
	y->alt = altura_maior(y) + 1;

	return y;
}

// Inserir um novo no na raiz x
struct nodo* inserir(struct nodo *x, struct nodo* novo) {
	if( x == NULL )
		return novo;

	if( novo->dado < x->dado )  {
		x->esq = inserir(x->esq, novo);
		x->esq->pai = x;
	}
	else {
		x->dir = inserir(x->dir, novo);
		x->dir->pai = x;
	}

	// calcula a altura do nó atual
	x->alt = altura_maior(x) + 1;

	// busca o fator de balaceamento
	int fb = fat_bal(x);

	// Verifica balanceamento e faz as rotacoes

	// Filho esquerdo do filho esquerdo de x (zig-zig)
	if( fb > 1 && novo->dado < x->esq->dado ) {
		return rotDir(x);
	}

	// Filho direito do filho esquerdo de x (zig-zag)
	if( fb > 1 && novo->dado >= x->esq->dado ) {
		x->esq = rotEsq(x->esq);
		return rotDir(x);
	}

	// Filho direito do filho direito de x (zig-zig)
	if( fb < -1 && novo->dado >= x->dir->dado ) {
		return rotEsq(x);
	}

	// Filho esquerdo do filho direito de x (zig-zag)
	if( fb < -1 && novo->dado < x->dir->dado ) {
		x->dir = rotDir(x->dir);
		return rotEsq(x);
	}

	// Balanceada
	return x;
}

// Inserir um no na arvore AVL
void inserirAvl(struct avl* T, int chave) {

	struct nodo* novo = malloc(sizeof(struct nodo));

	if( novo == NULL ) {
		//printf("Erro de alocação de no");
		exit(1);
	}

	novo->dado = chave;
	novo->pai = NULL;
	novo->esq = NULL;
	novo->dir = NULL;
	novo->alt = 1;

	T->raiz = inserir(T->raiz, novo);
}

// Remover um no da raiz x
struct nodo* remover(struct nodo* x, int chave) {
	if( x == NULL )
		return NULL;

	if( chave < x->dado ) {
		x->esq = remover(x->esq, chave);
		if( x->esq != NULL) x->esq->pai = x;
	}
	else {
		if( chave > x->dado ) {
			x->dir = remover(x->dir, chave);
			if( x->dir != NULL) x->dir->pai = x;
		}
		else {			
			// Encontrou o no
			if( x->esq == NULL ) {	
				struct nodo* temp = x->dir;
				if( temp == NULL ) {
					temp = x;
					x = NULL;
				} else {
					x->dado = temp->dado;
					x->esq = temp->esq;
					x->dir = temp->dir;
				}
				free(temp);
			} else if ( x->dir == NULL ) {
				struct nodo* temp = x->esq;
				if( temp == NULL ) {
					temp = x;
					x = NULL;
				} else {
					x->dado = temp->dado;
					x->esq = temp->esq;
					x->dir = temp->dir;
				}
				free(temp);
			}
			else {	// possui dois filhos
				struct nodo* temp = x->esq;

				// encontra o menor no da subarvore direita
				while(temp->dir != NULL ) 
					temp = temp->dir;

				x->dado = temp->dado;
				x->esq = remover(x->esq, temp->dado);
			}

		}
	}

	if( x == NULL )
		return NULL;

	// calcula a altura do nó atual
	x->alt = altura_maior(x) + 1;

	// busca o fator de balaceamento
	int fb = fat_bal(x);

	// Verifica balanceamento e faz as rotacoes

	// Filho esquerdo do filho esquerdo de x (zig-zig)
	if( fb > 1 && fat_bal(x->esq) >= 0 ) {
		return rotDir(x);
	}

	// Filho direito do filho esquerdo de x (zig-zag)
	if( fb > 1 && fat_bal(x->esq) < 0 ) {
		x->esq = rotEsq(x->esq);
		return rotDir(x);
	}

	// Filho direito do filho direito de x (zig-zig)
	if( fb < -1 && fat_bal(x->dir) <= 0 ) {
		return rotEsq(x);
	}

	// Filho esquerdo do filho direito de x (zig-zag)
	if( fb < -1 && fat_bal(x->dir) > 0  ) {
		x->dir = rotDir(x->dir);
		return rotEsq(x);
	}

	// Balanceada
	return x;	
}

// Remover um no na arvore AVL
void removerAvl(struct avl* T, int chave) {
	T->raiz = remover(T->raiz, chave);
}

int main() {
	struct avl *avl = cria_avl();
	if( !avl  ) {
		return 1;
	}

	char op;
	int dado;

	// Ler os dados de entrada para inserir na arvore
	while( scanf(" %c%d", &op, &dado) == 2 ) {

		if( op == 'i') {
			inserirAvl(avl, dado);
		} else if( op == 'r') {
			removerAvl(avl, dado);
		}
 	}

	inorder(avl->raiz, 0);
	
	return 0;
}
