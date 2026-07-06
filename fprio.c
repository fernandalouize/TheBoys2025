// TAD Fila de prioridades (FPRIO) genérica
// Carlos Maziero, DINF/UFPR, Out 2024
// Marcos Castilho, inclui as structs no arquivo.c, Out 2025
// Implementação com lista encadeada simples

// descreve um nodo da fila de prioridades
// NAO altere estas estruturas

#include <stdio.h>
#include <stdlib.h>
#include "fprio.h"

struct fprio_t *fprio_cria ()
{
  struct fprio_t *nova_fila;
  nova_fila = malloc(sizeof(struct fprio_t));

  // retorna NULL caso tenha erro de alocação 
  if (!nova_fila)
    return NULL;

  nova_fila -> num = 0;
  nova_fila -> prim = NULL;
  nova_fila -> fim = NULL;  // NOVO: inicializar ponteiro para o fim

  return nova_fila;
}

struct fprio_t *fprio_destroi (struct fprio_t *f)
{
  struct fpnodo_t *p; // para iterar
  struct fpnodo_t *aux; //para deletar
  p = f -> prim;

  while (p != NULL) // p vai iterar por todos os nodos + 1 e sempre liberar o anterior com aux
  {
    aux = p;
    p = p -> prox;
    free(aux);
  }

  // libera a lista em si 
  free(f);
  f = NULL;
  return f;
}
 
int fprio_insere (struct fprio_t *f, void *item, int tipo, int prio)
{
  struct fpnodo_t *p; // para iterar

  // erro caso a lista ou o item sejam nulos.
  if (!f || !item)
    return -1;

  // itera por todos os elementos para verificar se nenhum é repetido 
  // antes, verifica se a lista não é vazia
  if (f -> num != 0)
  {
    p = f -> prim;
    // se o item é repetido, retorna -1
    if (p -> item == item)
      return -1;

    // faz a mesma análise com todos os itens 
    while (p -> prox != NULL)
    {
      p = p -> prox; 
      if (p -> item == item)
        return -1; 
    }
  }
  
  // não sendo repetido, aloca o novo nodo
  struct fpnodo_t *novo_nodo;
  novo_nodo = malloc(sizeof(struct fpnodo_t));

  novo_nodo -> tipo = tipo;
  novo_nodo -> item = item;
  novo_nodo -> prio = prio;
  novo_nodo -> prox = NULL;
  
  // caso especial: inserção no início
  // Acontece quando a lista está vazia ou quando o elemento deve ser inserido no começo
  if ((f -> num == 0) || (f -> prim -> prio > prio))
  {
    novo_nodo -> prox = f -> prim;
    f -> prim = novo_nodo;
    
    // atualizar ponteiro fim se era o primeiro elemento
    if (f -> num == 0)
      f -> fim = novo_nodo;
    
    f -> num = f -> num + 1;
    
    return f -> num;
  }

  // reinicia o iterador
  p = f -> prim;

  //buscar posição correta mantendo FIFO para mesma prioridade
  while ((p -> prox != NULL) && (p -> prox -> prio <= prio))
  {
    if (p -> prox -> prio < prio)
      p = p -> prox;
    else
      p = p -> prox;
  }
  
  novo_nodo -> prox = p -> prox;
  p -> prox = novo_nodo;
  
  // atualizar ponteiro fim se inserido no final
  if (novo_nodo -> prox == NULL)
    f -> fim = novo_nodo;
  
  f -> num = f -> num + 1;

  return f -> num;
}

void *fprio_retira (struct fprio_t *f, int *tipo, int *prio)
{
  struct fpnodo_t *p;
  void *aux; // auxiliar para retirar o item do nodo


  // validação dos parametros
  if (!f || !tipo || !prio)
    return NULL;

  // iterador
  p = f -> prim;

  // retorna tudo nulo caso a lista esteja vazia
  if (p == NULL) 
  {
    return NULL;
  }

  // caso a lista não esteja vazia, retorna o primeiro
  *tipo = p -> tipo;
  *prio = p -> prio; 

  // corrije f agora que o 1 foi removido 
  f -> prim = f -> prim -> prox; 
  f -> num = f -> num - 1;
  
  // atualizar ponteiro fim se a lista ficou vazia
  if (f -> num == 0)
    f -> fim = NULL;

  aux = p -> item; // guarda o item para retornar
  free(p); // libera o nodo removido

  return aux;
}

int fprio_tamanho (struct fprio_t *f)
{
  if (f != NULL)
    return f -> num;

  return -1;
}

void fprio_imprime (struct fprio_t *f)
{
  // iterador
  struct fpnodo_t *p; //iterador
  p = f -> prim;

  if (p == NULL)
    return;

  // Itera até o último elemento elemento
  while (p -> prox != NULL) 
  {
    printf("(%d %d) ", p -> tipo, p -> prio);
    p = p -> prox;
  }
  
  printf("(%d %d)", p -> tipo, p -> prio);
  return;
}
