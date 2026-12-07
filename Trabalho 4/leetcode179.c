/*
===============================================================================

	LeetCode 179 - Maior Número ( Largest Number )

	-------------------------------------------------------------------
	ENUNCIADO ORIGINAL
	-------------------------------------------------------------------

	Dada uma lista de inteiros não negativos nums, organize-os de
	forma que formem o maior número possível e retorne esse número.

	Como o resultado pode ser muito grande, você precisa retornar uma
	string em vez de um inteiro.

	Exemplo 1:

		Entrada: nums = [10,2]
		Saída: "210"

	Exemplo 2:

		Entrada: nums = [3,30,34,5,9]
		Saída: "9534330"

	Restrições:

		1 <= nums.length <= 100
		0 <= nums[i] <= 10^9

	-------------------------------------------------------------------
	A PARTIR DAQUI NÃO FAZ PARTE DO ENUNCIADO ORIGINAL

	O texto abaixo é material de apoio com exemplos que podem não
	cobrir tudo que o enunciado acima dita.
	-------------------------------------------------------------------

	POR ONDE COMEÇAR

	Escreva sua solução dentro da função largestNumber, mais abaixo
	neste arquivo. É a função exigida pelo LeetCode.

	O CABEÇALHO DA FUNÇÃO largestNumber NÃO PODE SER ALTERADO: nome,
	tipo de retorno e parâmetros devem permanecer exatamente como
	estão. O RESTO DO ARQUIVO PODE SER MODIFICADO a vontade: crie
	funções auxiliares, structs, variáveis globais ou o que mais
	precisar.

	AVISO SOBRE OS TESTES

	Os 10 testes deste arquivo NÃO SÃO EXAUSTIVOS. Passar em todos
	eles não significa que a solução está correta. Para ser
	considerada correta, a solução precisa ser submetida ao LeetCode
	e passar em TODOS os testes da plataforma.

	Você pode ( e deve ) adicionar mais casos de teste no main para
	cobrir situações que os 10 daqui não cobrem.

	OBSERVAÇÕES SOBRE O ENUNCIADO

	Cada número de nums é usado inteiro: os dígitos de um número não
	podem ser separados nem reordenados. O que muda é só a ordem em
	que os números aparecem na concatenação.

	Cada nums[i] cabe em int ( 10^9 < 2147483647 ), mas o resultado
	não cabe em nenhum tipo inteiro: com 100 números de até 10
	dígitos, a resposta pode ter 1000 dígitos. Por isso o retorno é
	uma string, alocada com malloc.

	A resposta não pode ter zeros à esquerda. Se todos os números
	forem zero, a resposta é "0", e não "00" ou "000". Os testes 4 e
	5 cobrem esse caso; o teste 6 mostra que zeros junto de outros
	números continuam aparecendo.

	Funções da biblioteca padrão do C ( stdio.h, stdlib.h e
	string.h ) podem ser usadas.

	COMO USAR O qsort

	O qsort está em stdlib.h e ordena um array de qualquer tipo:

		void qsort( void *base, size_t n, size_t tamanho,
					int ( *comparar )( const void *, const void * ) );

		base     - endereço do primeiro elemento do array
		n        - quantidade de elementos
		tamanho  - tamanho em bytes de UM elemento ( use sizeof )
		comparar - função que você escreve e que diz a ordem

	O qsort não sabe o tipo dos elementos. Para decidir a ordem, ele
	chama a sua função de comparação passando dois ponteiros, a e b,
	cada um apontando para um ELEMENTO do array. A função deve
	retornar:

		um valor negativo  ->  a deve vir antes de b
		zero               ->  tanto faz a ordem entre a e b
		um valor positivo  ->  a deve vir depois de b

	Exemplo 1: ordenar inteiros em ordem crescente.

		int CompararInt( const void *a, const void *b ) {
			int x = *( const int * )a;
			int y = *( const int * )b;
			return ( x > y ) - ( x < y );
		}

		int v[] = { 5, 2, 9, 1 };
		qsort( v, 4, sizeof( int ), CompararInt );    // v = {1,2,5,9}

	Os ponteiros chegam como const void * e precisam ser convertidos
	para o tipo certo antes de ler o valor. Evite retornar x - y:
	com valores grandes a subtração estoura int.

	Exemplo 2: ordenar um array de strings ( char * ) em ordem
	alfabética.

		int CompararStr( const void *a, const void *b ) {
			const char *x = *( const char * const * )a;
			const char *y = *( const char * const * )b;
			return strcmp( x, y );
		}

		char *nomes[] = { "pera", "uva", "maca" };
		qsort( nomes, 3, sizeof( char * ), CompararStr );
		// nomes = { "maca", "pera", "uva" }

	Atenção ao detalhe deste exemplo: o elemento do array é um
	char *, então o ponteiro que a função recebe aponta para um
	char *, ou seja, é um char **. Por isso há DOIS níveis de
	ponteiro na conversão. Converter direto para const char * é um
	erro comum: compila, mas compara lixo.

	A ordem alfabética do exemplo 2 é só uma ilustração de como
	ordenar strings. Ela não é, necessariamente, a ordem que este
	problema pede: decidir o critério de comparação faz parte do
	exercício.

===============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
====================
largestNumber

	Assinatura exigida pelo LeetCode: NÃO ALTERE o cabeçalho abaixo
	( nome, tipo de retorno e parâmetros ). Funções auxiliares podem
	ser criadas livremente fora dela.

	Devolve uma string alocada com malloc contendo o maior número.
====================
*/

int comparar(int *nums){

}

char *largestNumber( int *nums, int numsSize ) {
    
	int *vetor = malloc( numsSize * sizeof(int)); 

    if( nums < 0){
        return 0; 
    }
   

    //qsort( nums, numsSize, sizeof( int * ), Compararint );
   

	( void )nums;
	( void )numsSize;
	char *res = malloc( 2 );
	strcpy( res, "?" );
	return res;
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
