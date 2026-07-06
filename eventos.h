// Header "eventos.h" do projeto "The Boys - 2025/2"
// Autor: Fernanda Louize Manhães Teles Domingues, GRR 20253371


// Contém as funcoes de todos os eventos, com excecao do evento fim 
#ifndef EVENTOS_H
#define EVENTOS_H

#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "inicializacoes.h"


// Processa a chegada de um heroi a uma base
// O heroi decide se espera na fila ou desiste
// Retorna 1 em sucesso ou 0 em caso de erro
int evento_chega(struct mundo *mundo, struct evento *evento);

// Processa um heroi que decide esperar na fila de uma base
// Insere o heroi na fila de espera e agenda um evento AVISA
// Retorna 1 em sucesso ou 0 em caso de erro
int evento_espera(struct mundo *mundo, struct evento *evento);

// Processa um heroi que desiste de esperar em uma base
// O heroi viaja para uma outra base aleatória 
// Retorna 1 em sucesso ou 0 em caso de erro
int evento_desiste(struct mundo *mundo, struct evento *evento);

// Processa o porteiro de uma base verificando a fila de espera
// Deixa os herois entrarem enquanto houver vagas na base e cria eventos ENTRA para eles
// Retorna 1 em sucesso ou 0 em caso de erro
int evento_avisa(struct mundo *mundo, struct evento *evento);

// Processa a entrada de um heroi em uma base
// O heroi é registrado na base e agenda sua saída
// Retorna 1 em sucesso ou 0 em caso de erro
int evento_entra(struct mundo *mundo, struct evento *evento);

// Processa a saída de um heroi de uma base
// O heroi é removido dos presentes, escolhe uma nova base aleatória e cria o evento avisa
// Retorna 1 em sucesso ou 0 em caso de erro
int evento_sai(struct mundo *mundo, struct evento *evento);

// Processa a viagem de um heroi entre duas bases
// Calcula a distância e duracao da viagem, agenda a chegada do heroi na base destino
// Retorna 1 em sucesso ou 0 em caso de erro
int evento_viaja(struct mundo *mundo, struct evento *evento);

// Processa a morte de um heroi durante uma missao
// Remove o heroi da base, marca seu status como morto e avisa o porteiro
// Retorna 1 em sucesso ou 0 em caso de erro
int evento_morre(struct mundo *mundo, struct evento *evento);

// Processa uma missao verificando se alguma base pode completá-la
// Busca bases com habilidades necessárias. Reagenda caso nenhuma tenha ou usa Composto V se possível
// Retorna 1 em sucesso ou 0 em caso de erro.
int evento_missao(struct mundo *mundo, struct evento *evento);

// Processa o fim da simulacao
// Define o mundo como desligado e imprime estatísticas finais
// Retorna 1 em sucesso
int evento_fim(struct mundo *mundo);

// Loop principal da simulacao que processa eventos da LEF
// Retira eventos em ordem de prioridade e executa os eventos até o mundo der desativado
void executa_lef(struct mundo *mundo);

// Libera toda a memoria alocada para o mundo e seus componentes
// Destroi herois, bases, missoes, LEF e a estrutura mundo
void destroi_mundo(struct mundo *mundo);

#endif