#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int Comparar( const void *a, const void *b ) {

    const char *numeroA = (const char *) a;
    const char *numeroB = (const char *) b;

    char primeiro[25];
    char segundo[25];

    strcpy( primeiro, numeroA );
    strcat( primeiro, numeroB );

    strcpy( segundo, numeroB );
    strcat( segundo, numeroA );

    return strcmp( segundo, primeiro );
}

char* largestNumber( int* nums, int numsSize ) {

    char numeros[100][20];

    for ( int i = 0; i < numsSize; i++ ) {
        sprintf( numeros[i], "%d", nums[i] );
    }

    qsort( numeros, numsSize, sizeof( numeros[0] ), Comparar );

    if ( numeros[0][0] == '0' ) {

        char *resposta = malloc( 2 );

        if ( resposta == NULL ) {
            return NULL;
        }

        strcpy( resposta, "0" );
        return resposta;
    }

    char *resposta = malloc( numsSize * 11 + 1 );

    if ( resposta == NULL ) {
        return NULL;
    }

    resposta[0] = '\0';

    for ( int i = 0; i < numsSize; i++ ) {
        strcat( resposta, numeros[i] );
    }

    return resposta;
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

	Compara o retorno de largestNumber com o resultado esperado
	hard-coded.
====================
*/
static int RodarTeste( int num, const int *entrada, int n,
					   const char *esperado ) {
	int *	nums;
	char *	res;
	int		ok;

	/* cópia defensiva: a função recebe int * não-const */
	nums = malloc( sizeof( int ) * n );
	memcpy( nums, entrada, sizeof( int ) * n );

	res = largestNumber( nums, n );
	ok = ( res != NULL && strcmp( res, esperado ) == 0 );

	printf( "Teste %2d: nums = ", num );
	ImprimirArray( entrada, n );
	printf( "\n  esperado = \"%s\"\n  obtido   = \"%s\"  ->  %s\n\n",
			esperado, res != NULL ? res : "(NULL)", ok ? "OK" : "FALHOU" );

	free( res );
	free( nums );
	return ok;
}

/*
====================
main
====================
*/
int main( void ) {
	int		passou;

	/* Teste 1: exemplo 1 do enunciado */
	int		t1[] = { 10, 2 };

	/* Teste 2: exemplo 2 do enunciado */
	int		t2[] = { 3, 30, 34, 5, 9 };

	/* Teste 3: um único número */
	int		t3[] = { 1 };

	/* Teste 4: todos zero - a resposta é "0", não "00" */
	int		t4[] = { 0, 0 };

	/* Teste 5: um único zero */
	int		t5[] = { 0 };

	/* Teste 6: zeros junto de outro número continuam na resposta */
	int		t6[] = { 0, 0, 1 };

	/* Teste 7: prefixo comum - "3" e "30" */
	int		t7[] = { 3, 30 };

	/* Teste 8: prefixo comum mais longo - "12" e "121" */
	int		t8[] = { 12, 121 };

	/* Teste 9: valores no limite das restrições ( 10^9 ) */
	int		t9[] = { 999999999, 1000000000 };

	/* Teste 10: caso maior com vários números de 3 e 4 dígitos */
	int		t10[] = { 824, 938, 1399, 5607, 6973, 5703, 9609, 4398, 8247 };

	passou = 0;
	passou += RodarTeste(  1, t1,  2, "210" );
	passou += RodarTeste(  2, t2,  5, "9534330" );
	passou += RodarTeste(  3, t3,  1, "1" );
	passou += RodarTeste(  4, t4,  2, "0" );
	passou += RodarTeste(  5, t5,  1, "0" );
	passou += RodarTeste(  6, t6,  3, "100" );
	passou += RodarTeste(  7, t7,  2, "330" );
	passou += RodarTeste(  8, t8,  2, "12121" );
	passou += RodarTeste(  9, t9,  2, "9999999991000000000" );
	passou += RodarTeste( 10, t10, 9, "9609938824824769735703560743981399" );

	/* Adicione aqui seus próprios casos de teste, no mesmo formato:
	   passou += RodarTeste( 11, arrayNums, tamanho, "resultado esperado" );
	   Lembre de ajustar o total impresso e a condição do return. */

	printf( "Resultado final: %d/10 testes passaram\n", passou );
	printf( "Lembrete: estes 10 testes NAO sao exaustivos. Submeta ao\n" );
	printf( "LeetCode e passe em todos os testes da plataforma.\n" );
	return passou == 10 ? 0 : 1;
}
