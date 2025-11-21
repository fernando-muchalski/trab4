Trabalho Prático 3: Implementação da Árvore AVL
Autor: Fernando José Muchalski
Universidade Federal do Paraná (UFPR)

================================================================================
Introdução
================================================================================

O presente trabalho, desenvolvido na disciplina Algoritmos e Estruturas de 
Dados (INFO7001), tem como objetivo implementar as operações de inserção e 
remoção de valores em uma árvore AVL. Uma árvore binária T é denominada AVL 
quando, para qualquer nó de T, as alturas de suas duas subárvores, esquerda e 
direita, diferem em módulo de até uma unidade (Szwarcfiter and Markenzon 2020).

Os dados de entrada são fornecidos pela entrada padrão (stdin), por meio de uma 
sequência de linhas que indicam o tipo da operação (i = inclusão, r = remoção) 
e o valor inteiro a ser inserido ou removido da árvore.

Ao término das operações, será gerada uma saída pela saída padrão (stdout), 
composta por uma sequência de linhas que apresentam cada valor armazenado na 
árvore e o respectivo nível em que o elemento se encontra. Para a geração dessa 
saída é realizado um percurso em ordem (inorder), de modo que os valores são 
exibidos em ordem crescente.

================================================================================
Estruturas de Dados
================================================================================

A implementação utiliza duas estruturas principais: uma para representar cada nó 
da árvore e outra para representar a árvore AVL como um todo.

Estrutura do nó

A estrutura "nodo" define os elementos básicos de cada nó da árvore AVL:

struct nodo {
    int dado;              // Valor armazenado no nó
    int alt;               // Altura do nó
    struct nodo* pai;      // Ponteiro para o nó pai
    struct nodo* esq;      // Ponteiro para o filho à esquerda
    struct nodo* dir;      // Ponteiro para o filho à direita
};

Cada nó armazena um valor inteiro "dado", que representa a informação principal 
a ser organizada na árvore.

O campo "alt" armazena a altura do nó, utilizada no cálculo do fator de 
balanceamento — elemento essencial para manter a árvore AVL equilibrada após 
operações de inserção ou remoção.

Como uma árvore AVL é uma BST (Binary Search Tree - Árvore Binária de Busca), 
cada nó possui dois ponteiros para seus filhos:

- o ponteiro "esq", que referencia o nó com valor menor que o valor atual, e
- o ponteiro "dir", que referencia o nó com valor maior.

Além disso, o ponteiro "pai" permite a navegação bidirecional na estrutura, 
facilitando percursos e operações de balanceamento.

Estrutura da árvore

A estrutura "avl" contém apenas um ponteiro para o nó raiz da árvore:

struct avl {
    struct nodo* raiz; // Nó raiz da árvore
};

Essa abordagem simplifica o gerenciamento da árvore, permitindo modificar a 
raiz de forma encapsulada pelas funções de manipulação ("inserirAvl", 
"removerAvl", etc.).

================================================================================
Algoritmos
================================================================================

O programa implementa as operacões fundamentais de uma arvore AVL: inserção, 
remoção, balanceamento e percurso em ordem. Mesmo não sendo utilizada no 
programa, a operação de busca na árvore também foi implementada.

Inserção
--------

A função "inserirAvl()" cria um novo nó e o insere na árvore chamando a função 
recursiva "inserir()". O algoritmo segue as regras de uma árvore binária de 
busca, comparando o valor a ser inserido com o valor do nó atual para decidir 
o lado da inserção.

Após cada inserção, a altura de cada nó é atualizada somando-se 1 à maior 
altura entre seus filhos. Em seguida, o fator de balanceamento é calculado 
como a diferença entre a altura do filho esquerdo e a altura do filho direito.

Dependendo do valor do fator (fb > 1 ou fb < -1), o nó pode estar desbalanceado.
Nesses casos, são realizadas rotações simples ou duplas:

- Rotação simples (zig-zig) à direita
- Rotação simples (zig-zig) à esquerda
- Rotação dupla (zig-zag) esquerda-direita
- Rotação dupla (zig-zag) direita-esquerda

Essas rotações são implementadas nas funções "rotDir()" e "rotEsq()", garantindo 
que a árvore permaneça balanceada.

Remoção
-------

A função "removerAvl()" chama a função recursiva "remover()", que busca o nó a 
ser removido e aplica as seguintes regras:

1. Nó folha: é removido diretamente.
2. Nó com um filho: é substituído por seu único filho.
3. Nó com dois filhos: o valor do nó é substituído pelo maior valor da subárvore 
   esquerda, e o nó duplicado é removido recursivamente.

Após a exclusão, a altura dos nós é recalculada e o balanceamento é verificado 
novamente, aplicando as rotações apropriadas quando necessário.

Percurso em ordem (inorder)
---------------------------

Ao término das operações, o programa realiza um percurso em ordem utilizando a 
função "inorder()", visitando os nós na sequência: subárvore esquerda, nó atual 
e subárvore direita. Durante o percurso, são impressos o valor armazenado e o 
nível de cada nó, resultando em uma listagem ordenada dos elementos da árvore.

================================================================================
Conclusão
================================================================================

O programa desenvolvido realiza as operações de inserção e remoção em uma árvore 
AVL, mantendo o balanceamento automático da estrutura após cada modificação.

A implementação, realizada em linguagem C, utiliza recursão, alocação dinâmica 
de memória e ponteiros para a manipulação da estrutura de dados.

As funções de rotação asseguram que a altura da árvore permaneça proporcional a 
O(log n), garantindo bom desempenho nas operações de busca e atualização.

================================================================================
Referência
================================================================================

Szwarcfiter, J.L. e Markenzon, L. (2020). Estruturas de Dados e Seus Algoritmos.
Universidade Federal do Rio de Janeiro, 3 edição.
