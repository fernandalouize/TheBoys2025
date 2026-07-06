#include "fila.h"
/* coloque demais includes aqui */
#include <stdlib.h>
#include <stdio.h>

struct fila_t *fila_cria ()
{
	struct fila_t *novaFila; 

	novaFila = malloc(sizeof(struct fila_t));

	if (!novaFila)
		return NULL;

	novaFila -> prim = NULL;
	novaFila -> ult = NULL;
	novaFila -> num = 0;

	return novaFila; 
}

struct fila_t *fila_destroi (struct fila_t *f)
{
	int i;
	struct fila_nodo_t *p; 
	struct fila_nodo_t *aux;

	if (f -> num == 0)
	{
		free(f);
		
		return NULL; 
	}

	p = f -> prim;
	for (i = 0; i < (f -> num); i++)
	{
		aux = p;
		p = p -> prox;
		free(aux);
	}

	free(f);
	return NULL; 
}

int fila_insere (struct fila_t *f, int item)
{
	struct fila_nodo_t *novoItem;
	novoItem = malloc(sizeof(struct fila_nodo_t));

	if (!novoItem)
		return 0;

	novoItem -> item = item;
	novoItem -> prox = NULL;

	// caso fila vazia
	if (f -> num == 0)
	{
		f -> prim = novoItem;
		f -> ult = novoItem;
		f -> num = 1; 

		return 1;
	}

	// caso fila não vazia
	f -> ult -> prox = novoItem;
	f -> ult = novoItem; 
	f -> num = (f -> num) + 1;

	return 1; 
}

int fila_retira (struct fila_t *f, int *item)
{
	struct fila_nodo_t *aux;

	// verifica se a fila está vazia
	if (f -> num == 0 || f -> prim == NULL)
		return 0;

	aux = f -> prim -> prox;
	*item = f -> prim -> item;

	free(f -> prim);
	
	f -> prim = aux; 
	f -> num = (f -> num) - 1;

	return 1;
}

int fila_tamanho (struct fila_t *f)
{
	if (!f)
		return -1;

	return f -> num; 
}

void fila_imprime (struct fila_t *f)
{
	int i;
	struct fila_nodo_t *p; 

	if (f -> num == 0)
		return; 

	p = f -> prim;
	printf("%d", p -> item);
	for (i = 1; i < (f -> num) ; i++ )
	{
		p = p -> prox;
		printf(" %d", p -> item);
	}

	return;

}