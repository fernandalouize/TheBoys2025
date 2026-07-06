// Header "inicializacoes.h" do projeto "The Boys - 2025/2"
// Autor: Fernanda Louize Manhães Teles Domingues, GRR 20253371

#ifndef INICIALIZACOES
#define INICIALIZACOES

#include <stdlib.h>
#include <stdio.h>
#include "conjunto.h"
#include "fila.h"
#include "fprio.h"
#include "config.h" 

/*
    TIPOS DE EVENTO

    TIPO 0 - CHEGA
    Eventos gerados: ESPERA (tipo 1) ou DESISTE (tipo 2)
    TIPO 1 - ESPERA
    Eventos gerados: AVISA (tipo 3)
    TIPO 2 - DESISTE
    Eventos gerados: VIAJA (tipo 6)
    TIPO 3 - AVISA
    Eventos gerados: ENTRA (tipo 4)
    TIPO 4 - ENTRA
    Eventos gerados: SAI (tipo 5)
    TIPO 5 - SAI
    Eventos gerados: VIAJA (tipo 6) e AVISA (tipo 3)
    TIPO 6 - VIAJA
    Eventos gerados: CHEGA (tipo 0)
    TIPO 7 - MORRE
    Eventos gerados: AVISA (tipo 3)
    TIPO 8 - MISSAO
    Eventos gerados: MORRE (tipo 7) ou MISSAO (tipo 8)
    TIPO 9 - FIM
    Eventos gerados: Nenhum
 */

struct coordenada
{
    int x; // Coordenada X no plano cartesiano
    int y; // Coordenada Y no plano cartesiano
};

struct heroi
{
    int id; // Identificador único do heroi
    struct cjto_t *habilidades; // habilidades do heroi
    int paciencia; // Nivel de paciencia do heroi
    int velocidade; // Velocidade de deslocamento do heroi
    int experiencia; // Pontos de exp acumulados (inicia em 0)
    int base;  // ID da base onde o heroi está atualmente (-1 se nao está em nenhuma)
    int estaVivo; // 1 se o heroi está vivo e 0 se está morto
};

struct base
{
    int id; // identificador da base
    int lotacaoMaxima; // numero maximo de herois na base
    int lotMaxAtingida; // maior numero de lotacao ja atingido pela base
    int missoes; // numero de missoes ja realizadas pela base
    struct fila_t *espera; // fila contendo o ID dos herois na fila de espera
    struct cjto_t *presentes; // conjunto com o ID dos herois presentes
    struct coordenada local; // localizacao da base no mundo
};

struct missao
{
    int id; // identificador da missao
    int tempo; // tempo em que  missao acontece
    int status; // 1 se a missao ja foi realizada, 0 se nao foi 
    int tentativas; // númreo de tentativas mal sucedidas
    struct cjto_t *habilidades; // conjunto com as habilidade necessárias
    struct coordenada local; // coordenadas da missao no mapa
};

struct mundo
{
    int numHerois; // Numero total de herois na simulação
    int numBases; // Numero total de bases no mundo
    int numMissoes; // Numero total de missões 
    int numHabilidades; // Numero total de habilidades diferentes disponíveis
    int numCompostosV;   // Numero de doses de Composto V disponíveis
    int ativo; // 1 se a simulaçao do mundo está ativa, 0 se está desativada 
    int relogio; // tempo atual do mundo da simulacao
    int eventosTratados; // numero de eventos ja tratados pela simulacao 
    struct heroi *herois[N_HEROIS]; // vetor de ponteiros para todos os herois 
    struct base *bases[N_BASES]; // vetor de ponteiros para todas as bases
    struct missao *missoes[N_MISSOES]; // vetor de ponteiros para todas as missões
    struct coordenada tamMundo; // tamanho maximo do mundo
    struct fprio_t *lef; // fila de prioridades da LEF 
};

// Guarda as informacões que serao passadas a um dado evento 
struct evento
{
    struct heroi *heroi; // Ponteiro para o heroi envolvido no evento 
    struct base *base; // Ponteiro para a base envolvida no evento 
    struct missao *missao; // Ponteiro para a missão envolvida no evento 
    int tempo; // Momento em que o evento ocorre (em minutos)
    int tipo;  // Tipo do evento
};


// Dado um vetor de ponteiro para herois, preenche com N_HEROIS herois dinamicamente alocados
void inicia_vetor_herois(struct heroi *vetorHerois[]);

// Dado um vetor de ponteiro para bases, preenche com N_BASE bases dinamicamente alocadas 
void inicia_vetor_bases(struct base *vetorBases[]);

// Dado um vetor de ponteiro para missoes, preenche com N_MISSOES missoes dinamicamente alocadas 
int inicia_missoes(struct missao *missoes[]);

// Cria e inicializa o mundoe todos os seus elementos
// Aloca memória para o mundo, cria a LEF, inicializa herois, bases e missões, e agenda eventos iniciais
// Retorna ponteiro para o mundo criado ou NULL em caso de erro
struct mundo *cria_mundo();

// Insere um evento na LEF 
// Valida o evento antes de inserir na LEF
// Retorna 1 em sucesso ou 0 em caso de erro
int insere_evento_lef(struct mundo *mundo, struct evento *evento);

// Agenda os eventos CHEGA iniciais para todos os herois
// Cada heroi é designado a uma base aleatória em um tempo aleatório
void inicia_lef_herois(struct mundo *mundo);

// Agenda todos os eventos de missao na LEF
// Cada missao é agendada em um tempo aleatório entre 0 e T_FIM_DO_MUNDO
void inicia_lef_missoes(struct mundo *mundo);

// Agenda o evento FIM que encerra a simulacao em T_FIM_DO_MUNDO
void inicia_lef_fim(struct mundo *mundo);

#endif