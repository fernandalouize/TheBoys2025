#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "inicializacoes.h"

// Imprime as estatísticas relacionadas as taxas de mortalidade dos heróis presentes no mundo
void estatisticas_taxa_mortalidade(struct mundo *mundo)
{
    int i, numMortos;
    float taxaMortalidade;

    // precisa de no mínimo um herói 
    if (N_HEROIS < 1)
        return;


    numMortos = 0;
    for (i = 0; i < N_HEROIS; i++)
        if (mundo -> herois[i] -> estaVivo == 0)
            numMortos = numMortos + 1;

    taxaMortalidade = (numMortos * 100.0) / N_HEROIS;

    printf("TAXA MORTALIDADE: %.1f%%\n", taxaMortalidade);
}

// Dado o mundo, imprime as estatísticas de cada herói presente no mundo e se está vivo ou não
void estatisticas_herois(struct mundo *mundo)
{
    int i;
    int idHeroi, pacHeroi, velHeroi, expHeroi;

    // Para cada herói, imprime as informações dele
    for (i = 0; i < N_HEROIS; i++)
    {
        // Variaveis para evitar um printf excessivmanete longo
        idHeroi = mundo -> herois[i] -> id;
        pacHeroi = mundo -> herois[i] -> paciencia;
        velHeroi = mundo -> herois[i] -> velocidade;
        expHeroi = mundo -> herois[i] -> experiencia;


        // Imprime uma mensagem diferente para heróis vivos ou mortos
        if (mundo -> herois[i] -> estaVivo == 1)
            printf("HEROI %2d VIVO PAC %3d VEL %4d EXP %4d HABS [ ", idHeroi, pacHeroi, velHeroi, expHeroi);
        else
            printf("HEROI %2d MORTO PAC %3d VEL %4d EXP %4d HABS [ ",idHeroi, pacHeroi, velHeroi, expHeroi);

        // Imprime o conjunto de habilidades independente de estar vivo ou morto
        cjto_imprime(mundo -> herois[i] -> habilidades);
        printf(" ]\n");
    }
    printf("\n");

}

// Dado um mundo, imprime as estatísticas de cada uma das bases do mundo
void estatisticas_bases(struct mundo *mundo)
{
    int i, idBase, lotBase, filaMax;

    // Para cada base, imprime as estatísticas
    for (i = 0; i < N_BASES; i++)
    {
        // Variaveis para evitar um printf excessivmanete longo
        idBase = mundo -> bases[i] -> id;
        lotBase = mundo -> bases[i] -> lotacaoMaxima;
        filaMax = mundo -> bases[i] -> lotMaxAtingida;

        printf("BASE %2d LOT %2d FILA MAX %2d MISSOES %d\n", idBase, lotBase, filaMax, mundo -> bases[i] -> missoes);
    }

    printf("\n");
}

// Imprime as estatísticas do total de eventos tratados e acerca das missões realizadas durante a simulação
void estatisticas_missoes(struct mundo *mundo)
{
    int i, minTentativas, maxTentativas, somaTentativas, numCumpridas;
    float mediaTentativas, mediaMissoesCumpridas;
    
    // Imprime o total de eventos processados durante a simulação
    printf("EVENTOS TRATADOS: %d\n", mundo -> eventosTratados);
    
    // Conta quantas missões foram cumpridas com sucesso
    numCumpridas = 0;
    for (i = 0; i < N_MISSOES; i++)
        if ((mundo -> missoes[i] -> status) == 1)
            numCumpridas = numCumpridas + 1;
    
    // Calcula o percentual de missões cumpridas
    mediaMissoesCumpridas = (numCumpridas * 100.0)/(mundo -> numMissoes);
    printf("MISSOES CUMPRIDAS: %d/%d (%.1f%%)\n", numCumpridas, N_MISSOES, mediaMissoesCumpridas);
    
    // Verifica se há missões para calcular estatísticas de tentativas
    if (N_MISSOES < 1)
        return;
    
    // Inicializa min, max e soma com os valores da primeira missão
    minTentativas = maxTentativas = somaTentativas = mundo -> missoes[0] -> tentativas;
    
    // Percorre todas as missões calculando mínimo, máximo e soma de tentativas
    for (i = 1; i < N_MISSOES; i++)
    {
        // Atualiza o máximo de tentativas se necessário
        if ((mundo -> missoes[i] -> tentativas) > maxTentativas)
            maxTentativas = mundo -> missoes[i] -> tentativas;
        
        // Atualiza o mínimo de tentativas se necessário
        if ((mundo -> missoes[i] -> tentativas) < minTentativas)
            minTentativas = mundo -> missoes[i] -> tentativas;
        
        // Acumula o total de tentativas
        somaTentativas = somaTentativas + mundo -> missoes[i] -> tentativas;
    }
    
    // Calcula a média de tentativas por missão
    mediaTentativas = somaTentativas / (float)(mundo -> numMissoes);
    printf("TENTATIVAS/MISSAO: MIN %d, MAX %d, MEDIA %.1f\n", minTentativas, maxTentativas, mediaTentativas);
}

void inicia_vetor_herois(struct heroi *vetorHerois[])
{
    int i, j;
    int numHabilidades, habSorteada;

    // Loop percorre o índice de todos os heróis 
    for (i = 0; i < N_HEROIS ; i++)
    {
        // Aloca e verifica a alocacao para a struct herói 
        vetorHerois[i] = malloc(sizeof(struct heroi));
        if (!vetorHerois[i])
            return;

        // Preenche os campos do herói
        vetorHerois[i] -> id = i;
        vetorHerois[i] -> experiencia = 0;
        vetorHerois[i] -> paciencia = rand() % 101;
        vetorHerois[i] -> velocidade = (rand() % 4951) + 50;
        vetorHerois[i] -> estaVivo = 1;
        vetorHerois[i] -> base = -1;
        numHabilidades = (rand() % 3) + 1;
        
        // Cria o conjunto de habilidades
        vetorHerois[i]  -> habilidades = cjto_cria(N_HABILIDADES);
        
        // Preenche o conunto de habilidades
        j = 0;
        while (j < numHabilidades)
        {
            habSorteada = rand() % N_HABILIDADES; 

            // Verifica se a habilidade é repetida
            if (cjto_pertence(vetorHerois[i] -> habilidades, habSorteada) == 0)
            {            
                // Insere a habilidade
                cjto_insere (vetorHerois[i]  -> habilidades, habSorteada);  
                j = j + 1; 
            }
        }
        
    //   printf("O HERÓI %d tem %d habilidades! \n", vetorHerois[i] -> id, cjto_card(vetorHerois[i]-> habilidades));
    }
}

void inicia_vetor_bases(struct base *vetorBases[])
{
    int i; 

    // Percorre todos os índices das bases
    for (i = 0; i < N_BASES ; i++)
    {
        // Aloca e verifica a alocacao da memória
        vetorBases[i] = malloc(sizeof(struct base));
        if (!vetorBases[i])
            return;

        // Breenche os campos de informacao da base
        vetorBases[i] -> id = i;
        vetorBases[i] -> local.x = rand() % N_TAMANHO_MUNDO;
        vetorBases[i] -> local.y = rand() % N_TAMANHO_MUNDO;
        vetorBases[i] -> lotacaoMaxima = (rand() % 8) + 3;
        vetorBases[i] -> presentes = cjto_cria(N_HEROIS);
        vetorBases[i] -> missoes = 0;
        vetorBases[i] -> lotMaxAtingida = 0;

        // Cria a fila de espera da base
        vetorBases[i] -> espera = fila_cria(); 
    }
}

int inicia_missoes(struct missao *missoes[])
{
    int i, j;
    int numHabilidades;    

    // Retorna caso o número de missões a serem criadas seja zero
    if (N_MISSOES == 0)
        return 0;
        
    // Percorre o índice de todas as bases
    for (i = 0; i < N_MISSOES ; i++)
    {
        // Aloca e verifica alocacao 
        missoes[i] = malloc(sizeof(struct missao));
        if (!missoes[i])
            return 0;
    
        // Preenche os campos    
        missoes[i] -> id = i;
        missoes[i] -> status = 0;
        missoes[i] -> tentativas = 0;

        // Decide o número de habilidades e cria o conjunto
        numHabilidades = (rand() % 5) + 6;
        missoes[i] -> habilidades = cjto_cria(numHabilidades); 

        // Preenche o conjunto de habilidades com habilidades aleatórias
        for (j = 0; j < numHabilidades; j++)
                cjto_insere (missoes[i] -> habilidades, rand() % N_HABILIDADES) ;  
            
        
        // Sorteia o local da missao 
        (missoes[i] -> local).x = rand() % N_TAMANHO_MUNDO;
        (missoes[i] -> local).y = rand() % N_TAMANHO_MUNDO;
    }

    return 1;
}

int evento_fim(struct mundo *mundo)
{
    // Incrementa os eventos tratatos do mundo
    mundo -> eventosTratados = mundo -> eventosTratados + 1;

    // Define a propriedade "ativo" como 0 (serve para parar a simulação)
    mundo -> ativo = 0;

    printf("%d: FIM \n", mundo -> relogio);
    printf("\n");

    // imprime as estatísticas
    estatisticas_herois(mundo);
    estatisticas_bases(mundo);
    estatisticas_missoes(mundo);
    estatisticas_taxa_mortalidade(mundo);

    return 1;
}

struct mundo *cria_mundo()
{ 
    struct mundo *novoMundo;
    novoMundo = malloc(sizeof(struct mundo));

    if (!novoMundo)
        return NULL;

    // Inicializa as variáveis dependentes dos Defines
    novoMundo -> numHerois = N_HEROIS;
    novoMundo -> numBases = N_BASES;
    novoMundo -> numMissoes = N_MISSOES;
    novoMundo -> numHabilidades = N_HABILIDADES;
    novoMundo -> numCompostosV = N_COMPOSTOS_V;
    (novoMundo -> tamMundo).x = N_TAMANHO_MUNDO;
    (novoMundo -> tamMundo).y = N_TAMANHO_MUNDO;
    novoMundo -> ativo = 1;
    novoMundo -> eventosTratados = 0;

    // Inicializa o relógio em T_INICIO
    novoMundo -> relogio = 0;

    // Cria a LEF como uma fila de prioridades
    novoMundo -> lef = fprio_cria();

    // Inicia os vetores de ponteiros 
    inicia_vetor_bases(novoMundo -> bases);
    inicia_vetor_herois(novoMundo -> herois);
    inicia_missoes(novoMundo -> missoes);
    
    // Adiciona os eventos iniciais na LEF 
    inicia_lef_herois(novoMundo);
    inicia_lef_missoes(novoMundo);
    inicia_lef_fim(novoMundo);

    return novoMundo;
}

void inicia_lef_herois(struct mundo *mundo)
{
    int i, tempo;
    struct evento *novoEvento;

    for (i = 0; i < N_HEROIS; i++)
    {
        // aloca espaco para um novo evento 
        novoEvento = malloc(sizeof(struct evento));

        if (!novoEvento)
            return;

        // Insere as informações do novo evento chega
        novoEvento -> base = (mundo -> bases)[rand() % N_BASES];
        novoEvento -> heroi = (mundo -> herois)[i];
        novoEvento -> missao = NULL;
        novoEvento -> tipo = 0;

        // obtem um tempo aleatório entre 0 e 4320 
        tempo = rand() % 4321; 
        novoEvento -> tempo = tempo;

        // insere na lef o evento CHEGA
        insere_evento_lef(mundo, novoEvento);
    }


}

void inicia_lef_missoes(struct mundo *mundo)
{
    int i;
    struct evento *novoEvento;

    // Para cada missao,
    for (i = 0; i < N_MISSOES; i++)
    {
        // Aloca o evento missao
        novoEvento = malloc(sizeof(struct evento));

        if (!novoEvento)
            return;

        // Preenche as características do evento missao e insere 
        novoEvento -> missao = mundo -> missoes[i]; 
        novoEvento -> heroi = NULL;
        novoEvento -> base = NULL;
        novoEvento -> tempo = rand() % (T_FIM_DO_MUNDO + 1);
        novoEvento -> tipo = 8;

        insere_evento_lef(mundo, novoEvento);
    }

}

int insere_evento_lef(struct mundo *mundo, struct evento *evento)
{
    if (!evento)
        return 0;
    
    // se nao retornou, o evento foi alocado
    // portanto, se falhar em outro quesito, ele será liberado antes do retorno 

    // Caso a LEF nao exista, retorna
    if (!(mundo -> lef) || !evento)
    {
        free(evento);
        return 0;
    }

    // Caso o tipo do evento seja inválido, retorna
    if (evento -> tipo > 9 || evento -> tipo < 0)
    {
        free(evento);
        return 0;
    }

    // Caso o tempo do evento seja inválido, retorna
    if (evento -> tempo > T_FIM_DO_MUNDO || evento -> tempo < 0)
    {
        free(evento);
        return 0;
    }
    
    // Estando tudo certo, insere o evento na LEF, usando o tempo como prioridade
    if (fprio_insere((mundo -> lef), evento, evento -> tipo , evento -> tempo) != -1)
        return 1;
    
    // Caso haja erro ao inserir, libera o evento e retorna 0
    free(evento);
    return 0;
}

void inicia_lef_fim(struct mundo *mundo)
{
    struct evento *eventoFim;

    eventoFim = malloc(sizeof(struct evento));
    if (!eventoFim)
        return;

    // Preenche as características do evento fim
    eventoFim -> missao = NULL;
    eventoFim -> heroi = NULL;
    eventoFim -> base = NULL;
    eventoFim -> tipo = 9;
    eventoFim -> tempo = T_FIM_DO_MUNDO;

    // Insere o evento fim na LEF
    insere_evento_lef(mundo, eventoFim);
}