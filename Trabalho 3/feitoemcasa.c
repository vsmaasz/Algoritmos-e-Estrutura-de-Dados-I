#include <stdio.h>
#include <stdlib.h>


struct TreeNode {
	int					val;
	struct TreeNode *	left;
	struct TreeNode *	right;
};


void Maior_r( struct TreeNode *root, int nivel, int *vetor, int *tamanho ) {

    if ( root == NULL ) {
        return;
    }

    if ( nivel == *tamanho ) {
        vetor[nivel] = root->val;
        (*tamanho)++;
    } else {
        if ( root->val > vetor[nivel] ) {
            vetor[nivel] = root->val;
        }
    }

    Maior_r( root->left, nivel + 1, vetor, tamanho );
    Maior_r( root->right, nivel + 1, vetor, tamanho );
}

int* largestValues( struct TreeNode *root, int *returnSize ) {

    int *vetor = malloc( 10000 * sizeof( int ) );

    *returnSize = 0;

    Maior_r( root, 0, vetor, returnSize );

    if ( *returnSize == 0 ) {
        free( vetor );
        return NULL;
    }

    return vetor;
}


#define NULO 0

static struct TreeNode *CriarArvore( const int *vals, const char *presente,
									 int n ) {
	struct TreeNode **	nos;
	struct TreeNode *	raiz;
	int					i;
	int					filho;

	if ( n == 0 || !presente[0] ) {
		return NULL;
	}

	nos = malloc( sizeof( struct TreeNode * ) * n );
	for ( i = 0; i < n; i++ ) {
		if ( presente[i] ) {
			nos[i] = malloc( sizeof( struct TreeNode ) );
			nos[i]->val = vals[i];
			nos[i]->left = NULL;
			nos[i]->right = NULL;
		} else {
			nos[i] = NULL;
		}
	}

	filho = 1;
	for ( i = 0; i < n && filho < n; i++ ) {
		if ( nos[i] == NULL ) {
			continue;
		}
		if ( filho < n ) {
			nos[i]->left = nos[filho];
			filho++;
		}
		if ( filho < n ) {
			nos[i]->right = nos[filho];
			filho++;
		}
	}

	raiz = nos[0];
	free( nos );
	return raiz;
}

/*
====================
LiberarArvore_r
====================
*/
static void LiberarArvore_r( struct TreeNode *no ) {
	if ( no == NULL ) {
		return;
	}
	LiberarArvore_r( no->left );
	LiberarArvore_r( no->right );
	free( no );
}

/*
====================
ImprimirEntrada

	Mostra a árvore na notação do LeetCode, com null nos ausentes.
====================
*/
static void ImprimirEntrada( const int *vals, const char *presente, int n ) {
	int		i;

	printf( "[" );
	for ( i = 0; i < n; i++ ) {
		if ( presente[i] ) {
			printf( "%d", vals[i] );
		} else {
			printf( "null" );
		}
		if ( i + 1 < n ) {
			printf( "," );
		}
	}
	printf( "]" );
}

/*
====================
ImprimirArray
====================
*/
static void ImprimirArray( const int *a, int n ) {
	int		i;

	printf( "[" );
	for ( i = 0; i < n; i++ ) {
		printf( "%d%s", a[i], i + 1 < n ? "," : "" );
	}
	printf( "]" );
}

/*
====================
RodarTeste

	Compara o retorno de largestValues com o resultado esperado
	hard-coded. Confere o tamanho devolvido em returnSize e depois
	valor por valor.
====================
*/
static int RodarTeste( int num, const int *vals, const char *presente, int n,
					   const int *esperado, int nEsp ) {
	struct TreeNode *	raiz;
	int *				res;
	int					tam;
	int					ok;
	int					i;

	raiz = CriarArvore( vals, presente, n );

	tam = -1;
	res = largestValues( raiz, &tam );

	ok = ( tam == nEsp );
	if ( ok ) {
		for ( i = 0; i < nEsp; i++ ) {
			if ( res == NULL || res[i] != esperado[i] ) {
				ok = 0;
				break;
			}
		}
	}

	printf( "Teste %2d: root = ", num );
	ImprimirEntrada( vals, presente, n );
	printf( "\n  esperado = " );
	ImprimirArray( esperado, nEsp );
	printf( "\n  obtido   = " );
	if ( tam < 0 ) {
		printf( "( returnSize nao foi definido )" );
	} else if ( res == NULL && tam == 0 ) {
		printf( "[]" );
	} else if ( res == NULL ) {
		printf( "( NULL com returnSize = %d )", tam );
	} else {
		ImprimirArray( res, tam );
	}
	printf( "  ->  %s\n\n", ok ? "OK" : "FALHOU" );

	free( res );
	LiberarArvore_r( raiz );
	return ok;
}

/*
====================
main
====================
*/
int main( void ) {
	int		passou;

	/* Teste 1: exemplo 1 do enunciado - [1,3,2,5,3,null,9] */
	int		v1[] = { 1, 3, 2, 5, 3, NULO, 9 };
	char	p1[] = { 1, 1, 1, 1, 1, 0, 1 };
	int		e1[] = { 1, 3, 9 };

	/* Teste 2: exemplo 2 do enunciado - [1,2,3] */
	int		v2[] = { 1, 2, 3 };
	char	p2[] = { 1, 1, 1 };
	int		e2[] = { 1, 3 };

	/* Teste 3: ÁRVORE VAZIA - resposta vazia e returnSize = 0 */
	int		v3[] = { NULO };
	char	p3[] = { 0 };
	int		e3[] = { 0 };

	/* Teste 4: um único nó */
	int		v4[] = { 5 };
	char	p4[] = { 1 };
	int		e4[] = { 5 };

	/* Teste 5: nó único com INT_MIN - quebra quem inicializa com 0 */
	int		v5[] = { -2147483647 - 1 };
	char	p5[] = { 1 };
	int		e5[] = { -2147483647 - 1 };

	/* Teste 6: linha inteira com INT_MIN */
	int		v6[] = { 1, -2147483647 - 1, -2147483647 - 1 };
	char	p6[] = { 1, 1, 1 };
	int		e6[] = { 1, -2147483647 - 1 };

	/* Teste 7: árvore degenerada só para a esquerda */
	int		v7[] = { 1, 2, NULO, 3, NULO, 4 };
	char	p7[] = { 1, 1, 0, 1, 0, 1 };
	int		e7[] = { 1, 2, 3, 4 };

	/* Teste 8: árvore degenerada só para a direita */
	int		v8[] = { 1, NULO, 2, NULO, 3, NULO, 4 };
	char	p8[] = { 1, 0, 1, 0, 1, 0, 1 };
	int		e8[] = { 1, 2, 3, 4 };

	/* Teste 9: maior da última linha está no ramo da direita */
	int		v9[] = { 10, 5, 15, 3, 7, NULO, 18 };
	char	p9[] = { 1, 1, 1, 1, 1, 0, 1 };
	int		e9[] = { 10, 15, 18 };

	/* Teste 10: valores negativos e zero misturados */
	int		v10[] = { 0, -1, -2, -3, -4, -5, -6 };
	char	p10[] = { 1, 1, 1, 1, 1, 1, 1 };
	int		e10[] = { 0, -1, -3 };

	passou = 0;
	passou += RodarTeste(  1, v1,  p1,  7, e1,  3 );
	passou += RodarTeste(  2, v2,  p2,  3, e2,  2 );
	passou += RodarTeste(  3, v3,  p3,  1, e3,  0 );
	passou += RodarTeste(  4, v4,  p4,  1, e4,  1 );
	passou += RodarTeste(  5, v5,  p5,  1, e5,  1 );
	passou += RodarTeste(  6, v6,  p6,  3, e6,  2 );
	passou += RodarTeste(  7, v7,  p7,  6, e7,  4 );
	passou += RodarTeste(  8, v8,  p8,  7, e8,  4 );
	passou += RodarTeste(  9, v9,  p9,  7, e9,  3 );
	passou += RodarTeste( 10, v10, p10, 7, e10, 3 );

	/* Adicione aqui seus próprios casos de teste, no mesmo formato:
	   um array de valores, um array de marcas ( 1 = presente,
	   0 = null ) e o array esperado:
	   passou += RodarTeste( 11, vals, presente, n, esperado, nEsp );
	   Lembre de ajustar o total impresso e a condição do return. */

	printf( "Resultado final: %d/10 testes passaram\n", passou );
	printf( "Lembrete: estes 10 testes NAO sao exaustivos. Submeta ao\n" );
	printf( "LeetCode e passe em todos os testes da plataforma.\n" );
	return passou == 10 ? 0 : 1;
}
