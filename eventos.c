#include <stdlib.h>
#include <stdio.h>

#include "eventos.h"


// Incrementa o contador de eventos tratados do mundo
// Retorna o novo valor do contador
int incrementa_numero_eventos(struct mundo *mundo)
{
    return (mundo -> eventosTratados = mundo -> eventosTratados + 1);
}

// Calcula a distância entre duas coordenadas
// e retorna a distância calculada como um inteiro
int calcula_distancia(struct coordenada cord1, struct coordenada cord2)
{
    return sqrt((cord1.x - cord2.x)*(cord1.x - cord2.x) + (cord1.y - cord2.y)*(cord1.y - cord2.y));
}

// Percorre todos os heróis presentes na base e agrupa todas as suas habilidades
// Retorna um conjunto com todas as habilidades dos heróis presentes
struct cjto_t *obtem_habilidades_base(struct mundo *mundo, struct base *base)
{
    int i, j;
    struct cjto_t *habilidades;

    habilidades = cjto_cria(N_HABILIDADES);
    
    if (!habilidades)
        return NULL;

    for (i = 0; i < N_HEROIS; i++)
    {
        if (cjto_pertence(base -> presentes, i))
        {
            for (j = 0; j < N_HABILIDADES; j++)
            {
                if (cjto_pertence(mundo -> herois[i] -> habilidades, j))
                    cjto_insere(habilidades, j);
            }
        }
    }

    return habilidades;
}


// Incrementa a experiência de todos os heróis presentes no conjunto
// Cada herói recebe +1 ponto de experiência
void incrementa_exp(struct mundo *mundo, struct cjto_t *heroisPresentes)
{
    int i;

    // para cada herói, se estiver no conjunto de heróis presentes ganha +1 xp
    for (i = 0; i < N_HEROIS ; i++)
        if (cjto_pertence(heroisPresentes, i))
            mundo -> herois[i] -> experiencia = (mundo -> herois[i] -> experiencia) + 1;
}


// Identifica o herói com maior experiência no mundo e retorna seu ID 
int heroi_mais_experiente(struct mundo *mundo)
{
    int i, maiorExp, maiorId;

    // define herói id 0 como mias experiente 
    maiorId = 0;
    maiorExp = mundo -> herois[maiorId] -> experiencia;

    // para cada herói, atualiza a maior experiência. 
    for (i = 1; i < N_HEROIS ; i++)
        if (mundo -> herois[i] -> experiencia > maiorExp)
        {
            maiorId = i;
            maiorExp = mundo -> herois[maiorId] -> experiencia;
        }
    
    return maiorId;
}

int evento_chega(struct mundo *mundo, struct evento *evento)
{
    struct evento *novoEvento;
    int tamFilaEspera, espera;

    incrementa_numero_eventos(mundo);
    
    // Deve receber um herói e este deve estar vivo.Também deve receber uma base. Se nao receber, retorna
    if (evento -> heroi == NULL ||  evento -> base == NULL || evento -> heroi -> estaVivo == 0)
        return 0;

    // Obtem a quantidade de heróis na fila
    tamFilaEspera = fila_tamanho(evento -> base -> espera);

    // Se há vagas e a fila está vazia, ele vai esperar
    // Senao, verifica a condicao de espera
    if ((tamFilaEspera == 0) && (cjto_card(evento -> base -> presentes) < evento -> base -> lotacaoMaxima))
        espera = 1;
    else if ((evento -> heroi -> paciencia) > (10 * tamFilaEspera))
        espera = 1;
    else
        espera = 0;    

    // Independentemente da escolha, será necessário alocar um novo evento
    novoEvento = malloc(sizeof(struct evento));

    if (!novoEvento)
        return 0;

    // As características desse novo evento sao iguais a do evento passado nos parâmetros
    *novoEvento = *evento;

    // Define tipo como espera caso vá esperar. Senao, define tipo como desiste
    if (espera == 1)
    {
        novoEvento -> tipo = 1; 
        printf("%6d: CHEGA HEROI %2d BASE %d (%2d/%2d) ESPERA \n", evento -> tempo, evento -> heroi -> id, evento -> base -> id, tamFilaEspera, evento -> base -> lotacaoMaxima);
    }
    else
    {
        novoEvento -> tipo = 2;
        printf("%6d: CHEGA HEROI %2d BASE %d (%2d/%2d) DESISTE \n", evento -> tempo, evento -> heroi -> id, evento -> base -> id, tamFilaEspera, evento -> base -> lotacaoMaxima);
    }

    insere_evento_lef(mundo, novoEvento);

    return 1;
}

int evento_espera(struct mundo *mundo, struct evento *evento)
{
    struct evento *eventoAvisa;

    incrementa_numero_eventos(mundo);


    // O evento deve conter um herói e ele deve estar vivo.
    if (evento -> heroi == NULL || (evento -> heroi -> estaVivo) == 0)
        return 0;

    printf("%6d: ESPERA HEROI %2d BASE %d (%2d) \n", evento -> tempo, evento -> heroi -> id, evento -> base -> id, fila_tamanho(evento -> base -> espera));

    // Insere na fila de espera da base o ID do herói 
    fila_insere(evento -> base -> espera, evento -> heroi -> id);

    // Atualiza a lotacao máxima atingida se necesśario 
    if (fila_tamanho(evento -> base -> espera) > evento -> base -> lotMaxAtingida)
        evento -> base -> lotMaxAtingida = fila_tamanho(evento -> base -> espera);
    
    eventoAvisa = malloc(sizeof(struct evento));
    if (!eventoAvisa)
        return 0;

    // Preenche o evento avisa e insere na LEF
    eventoAvisa -> base = evento -> base;
    eventoAvisa -> tempo = evento -> tempo;
    eventoAvisa -> missao = NULL;
    eventoAvisa -> heroi = NULL;
    eventoAvisa -> tipo = 3;

    insere_evento_lef(mundo, eventoAvisa);

    return 1;
}

int evento_desiste(struct mundo *mundo, struct evento *evento)
{
    struct evento *eventoViaja;

    incrementa_numero_eventos(mundo);


    // Deve receber um herói e ele deve estar vivo
    if (evento -> heroi == NULL || evento -> heroi -> estaVivo == 0)
        return 0;
    
    printf("%6d: DESIST HEROI %2d BASE %d\n", evento -> tempo, evento -> heroi -> id, evento -> base -> id);

    eventoViaja = malloc(sizeof(struct evento));
    if (!eventoViaja)
        return 0;

    //escolhe uma base aleatória para viajar o herói
    eventoViaja -> base = mundo -> bases[rand() % (N_BASES)];
    eventoViaja -> tempo = evento -> tempo;
    eventoViaja -> missao = NULL;
    eventoViaja -> heroi = evento -> heroi;
    eventoViaja -> tipo = 6; // define o tipo do novo evento com viaja

    insere_evento_lef(mundo, eventoViaja);

    return 1;
}

int evento_avisa(struct mundo *mundo, struct evento *evento)
{
    int tamFila, idHeroiRetirado;
    struct evento *eventoEntra;

    incrementa_numero_eventos(mundo);

    tamFila = fila_tamanho(evento -> base -> espera);

    // Imprime as informacões do evento avisa
    printf("%6d: AVISA PORTEIRO BASE %d (%2d/%2d) FILA [ ", evento -> tempo, evento -> base -> id, cjto_card(evento -> base -> presentes), evento -> base -> lotacaoMaxima);
    fila_imprime(evento -> base -> espera);
    printf(" ] \n");

    
    // Verifica se a base do evento ainda tem espaco e se há heróis na fila de espera
    while((cjto_card(evento -> base -> presentes) < evento -> base -> lotacaoMaxima) && tamFila > 0)
    {
        // Retira da fila de espera da base 
        fila_retira(evento -> base -> espera, &idHeroiRetirado);

        cjto_insere(evento -> base -> presentes, idHeroiRetirado);

        printf("%6d: AVISA PORTEIRO BASE %d ADMITE %2d\n", evento -> tempo, evento -> base -> id, idHeroiRetirado);

        // Aloca o evento entra e verifica a alocacao 
        eventoEntra = malloc(sizeof(struct evento));
        if (!eventoEntra)
            return 0;

        // Preenche as informacẽos do evento entra e insere na LEF
        eventoEntra -> base = evento -> base;
        eventoEntra -> tempo = evento -> tempo;
        eventoEntra -> missao = NULL;
        eventoEntra -> heroi = mundo -> herois[idHeroiRetirado];
        eventoEntra -> tipo = 4;

        insere_evento_lef(mundo, eventoEntra);


        // Atualiza o tamanho da fila da base
        tamFila = fila_tamanho(evento -> base -> espera);
    } 

    return 1;
}

int evento_entra(struct mundo *mundo, struct evento *evento)
{
    int TPB, auxTempo;
    struct evento *eventoSai;

    incrementa_numero_eventos(mundo);

    // Deve receber um herói e ele deve estar vivo
    if (!(evento -> heroi) || evento -> heroi -> estaVivo == 0)
        return 0;

    // Altera a base do herói e calcula o Tempo de Permanência na Base
    evento -> heroi -> base = evento -> base -> id;
    TPB = 15 + (evento -> heroi -> paciencia)*((rand() % 20) + 1);

    // Cria, preenche e insere o evento sai
    eventoSai = malloc(sizeof(struct evento));

    if (!eventoSai)
        return 0;

    eventoSai -> base = evento -> base;
    eventoSai -> tempo = (evento -> tempo) + TPB;
    eventoSai -> missao = NULL;
    eventoSai -> heroi = evento -> heroi;
    eventoSai -> tipo = 5; // define o tipo do novo evento com SAI

    auxTempo = eventoSai -> tempo;

    insere_evento_lef(mundo, eventoSai);
    printf("%6d: ENTRA HEROI %2d BASE %d (%2d/%2d) SAI %d\n", evento -> tempo, evento -> heroi -> id, evento -> base -> id, cjto_card(evento -> base -> presentes), evento -> base -> lotacaoMaxima, auxTempo);
    return 1;
}

int evento_sai(struct mundo *mundo, struct evento *evento)
{
    int baseAleatoria;
    struct evento *eventoViaja, *eventoAvisa;

    incrementa_numero_eventos(mundo);

    if (!(evento -> heroi) || !(evento -> base) || evento -> heroi -> estaVivo == 0)
        return 0;

    // retira H do conjunto de presentes na base
    cjto_retira(evento -> base -> presentes, evento -> heroi -> id);

    baseAleatoria = rand() % N_BASES;

    printf("%6d: SAI HEROI %2d BASE %d (%2d/%2d)\n", evento -> tempo, evento -> heroi -> id, evento -> base -> id, cjto_card(evento -> base -> presentes), evento -> base -> lotacaoMaxima);

    // cria e insere o evento VIAJA
    eventoViaja = malloc(sizeof(struct evento));

    if (!eventoViaja)
        return 0;
    eventoViaja -> base = mundo -> bases[baseAleatoria];
    eventoViaja -> tempo = evento -> tempo;
    eventoViaja -> missao = NULL;
    eventoViaja -> heroi = evento -> heroi;
    eventoViaja -> tipo = 6;

    insere_evento_lef(mundo, eventoViaja);

    // cria e insere o evento AVISA
    eventoAvisa = malloc(sizeof(struct evento));

    if (!eventoAvisa)
        return 0;

    eventoAvisa -> base = evento -> base;
    eventoAvisa -> tempo = evento -> tempo;
    eventoAvisa -> missao = NULL;
    eventoAvisa -> heroi = NULL;
    eventoAvisa -> tipo = 3;

    insere_evento_lef(mundo, eventoAvisa);
    return 1;
}

int evento_viaja(struct mundo *mundo, struct evento *evento)
{
    int distancia, duracao;
    struct coordenada inicio, final;
    struct evento *eventoChega;    

    incrementa_numero_eventos(mundo);

    
    // Deve receber um herói, uma base e o herói nao pode vaijar se estiver morto
    if (evento -> heroi == NULL || evento -> base == NULL || evento -> heroi -> estaVivo == 0)
        return 0;
    
    // verifica se a base é válida
    if (evento -> heroi -> base < 0 || evento -> heroi -> base >= (mundo -> numBases))
        return 0;

    // Obtem as coordenadas de inicio e final
    inicio = (mundo -> bases[evento -> heroi -> base]) -> local;
    final = evento -> base -> local;

    // Calcula a distancia e duracao da viagem
    distancia = sqrt((inicio.x - final.x)*(inicio.x - final.x) + (inicio.y - final.y)*(inicio.y - final.y));
    duracao = distancia / (evento -> heroi -> velocidade);

    // Aloca, cria e insere o evento chega
    eventoChega = malloc(sizeof(struct evento));

    if (!eventoChega)
        return 0;

    eventoChega -> base = evento -> base;
    eventoChega -> tempo = (evento -> tempo) + duracao;
    eventoChega -> missao = NULL;
    eventoChega -> heroi = evento -> heroi;
    eventoChega -> tipo = 0;

    printf("%6d: VIAJA HEROI %2d BASE %d BASE %d DIST %d VEL %d CHEGA %d\n", evento -> tempo, evento -> heroi -> id, evento -> heroi -> base, evento -> base -> id, distancia, evento -> heroi -> velocidade, eventoChega -> tempo);
    insere_evento_lef(mundo, eventoChega);

    return 1;    
}

int evento_morre(struct mundo *mundo, struct evento *evento)
{
    struct evento *eventoAvisa;

    incrementa_numero_eventos(mundo);

    // O evento morre DEVE receber um herói e ele deve estar vivo
    // Verifica se as informacões passadas estao corretas
    if (evento -> heroi == NULL || evento -> heroi -> estaVivo == 0 || evento -> base == NULL || evento -> missao == NULL)
        return 0;

    // Retira o herói dos heróis presentes na sua base
    cjto_retira(mundo -> bases[evento -> heroi -> base] -> presentes, evento -> heroi -> id);

    // Define "estaVivo" como falso 
    evento -> heroi -> estaVivo = 0;

    // Aloca e preenche as informacoes do evento avisa
    eventoAvisa = malloc(sizeof(struct evento));
    if (!eventoAvisa)
        return 0;

    eventoAvisa -> base = mundo -> bases[evento -> heroi -> base];
    eventoAvisa -> tempo = evento -> tempo;
    eventoAvisa -> missao = NULL;
    eventoAvisa -> heroi = NULL;
    eventoAvisa -> tipo = 3;

    // Imprime as informacões do evento morre
    printf("%6d: MORRE HEROI %2d MISSAO %d\n", evento -> tempo, evento -> heroi -> id, evento -> missao -> id);
    
    // insere na LEF o evento avisa
    insere_evento_lef(mundo, eventoAvisa);

    return 1;   
}
int evento_missao(struct mundo *mundo, struct evento *evento)
{
    struct fprio_t *basesAptas;
    struct evento *novoEvento;
    int i, idResponsavel, distanciaResponsavel;
    struct cjto_t *habilidadesBase;
    
    // Incrementa contador de eventos tratados
    mundo -> eventosTratados = mundo -> eventosTratados + 1;

    // Cria fila de prioridade para armazenar bases que podem cumprir a missão
    basesAptas = fprio_cria(); 

    // Para cada base, verifica se possui as habilidades necessárias para a missão
    for (i = 0 ; i < N_BASES ; i++)
    {
        // Obtém todas as habilidades disponíveis na base atual
        habilidadesBase = obtem_habilidades_base(mundo, mundo -> bases[i]);
        
        // Se a base tem todas as habilidades requeridas, adiciona na fila ordenada por distância
        if (cjto_contem(evento -> missao -> habilidades, habilidadesBase) == 1)
            fprio_insere(basesAptas, mundo -> bases[i], i, calcula_distancia(mundo -> bases[i] -> local, evento -> missao -> local));
        
        cjto_destroi(habilidadesBase);
    }

    // Registra mais uma tentativa de cumprimento da missão
    evento -> missao -> tentativas = (evento -> missao -> tentativas) + 1;
    
    // Imprime informações da tentativa e habilidades requeridas
    printf("%6d: MISSAO %d TENT %d HAB REQ: [ ", evento -> tempo, evento -> missao -> id, evento -> missao -> tentativas);
    cjto_imprime(evento -> missao -> habilidades);
    printf(" ] \n");

    // Se existe pelo menos uma base capaz de cumprir a missão
    if (fprio_tamanho(basesAptas) > 0)
    {
        // Retira a base mais próxima (menor distância) da fila de prioridade
        fprio_retira(basesAptas, &idResponsavel, &distanciaResponsavel);

        // Marca missão como cumprida e incrementa XP dos heróis presentes na base
        evento -> missao -> status = 1;
        incrementa_exp(mundo, mundo -> bases[idResponsavel] -> presentes);
        
        // Incrementa contador de missões cumpridas pela base
        mundo -> bases[idResponsavel] -> missoes = (mundo -> bases[idResponsavel] -> missoes) + 1;

        // Obtém e imprime as habilidades da base que cumpriu a missão
        habilidadesBase = obtem_habilidades_base(mundo, mundo -> bases[idResponsavel]);
        printf("%6d: MISSAO %d CUMPRIDA BASE %d HABS: [", evento -> tempo, evento -> missao -> id, idResponsavel);
        cjto_imprime(habilidadesBase);
        printf(" ]\n");

        // Libera memória do conjunto de habilidades e da fila de bases aptas
        cjto_destroi(habilidadesBase);
        fprio_destroi(basesAptas);
        return 1;
    }

    // Nenhuma base apta encontrada - libera a fila vazia
    fprio_destroi(basesAptas);

    // Aloca evento para reagendar missão ou usar Composto V
    novoEvento = malloc(sizeof(struct evento));
    if (!novoEvento)
        return 0;

    // Verifica se pode usar Composto V
    if (mundo -> numCompostosV > 0 && ((evento -> tempo % 2500) == 0))
    {
        // Consome um Composto V e marca missão como cumprida
        mundo -> numCompostosV = (mundo -> numCompostosV) - 1;
        evento -> missao -> status = 1;

        // Escolhe o herói mais experiente para usar o Composto V
        idResponsavel = heroi_mais_experiente(mundo);

        // Incrementa contador de missões da base do herói escolhido
        mundo -> bases[mundo -> herois[idResponsavel] -> base] -> missoes = (mundo -> bases[mundo -> herois[idResponsavel] -> base] -> missoes) + 1;
    
        // Cria evento MORRE para o herói que usará o Composto V
        novoEvento -> base = mundo -> bases[mundo -> herois[idResponsavel] -> base];
        novoEvento -> tempo = evento -> tempo;
        novoEvento -> missao = evento -> missao;
        novoEvento -> heroi = mundo -> herois[idResponsavel];
        novoEvento -> tipo = 7;

        insere_evento_lef(mundo, novoEvento);

        // Dá XP aos heróis presentes na base
        incrementa_exp(mundo, mundo -> bases[mundo -> herois[idResponsavel] -> base] -> presentes);
        
        // Remove o XP do herói que morreu (compensa o incremento anterior)
        mundo -> herois[idResponsavel] -> experiencia = (mundo -> herois[idResponsavel] -> experiencia) - 1;
        return 1;
    }

    // Missão impossível no momento - reagenda para 24h (1440 minutos) depois
    *novoEvento = *evento;
    novoEvento -> tempo = (evento -> tempo) + 24*60;
    printf("%6d: MISSAO %d IMPOSSIVEL\n", evento -> tempo, evento -> missao -> id);

    insere_evento_lef(mundo, novoEvento);
    return 1;
}

void executa_lef(struct mundo *mundo)
{
    struct evento *eventoAtual; //Iterador para manter o evento sendo executado 
    int prioAtual, tipoAtual; 

    // Retira o evento de menor prioridade da LEF
    eventoAtual = fprio_retira(mundo -> lef, &tipoAtual, &prioAtual);

    // Enquanto o Evento Atual nao for nulo,
    while (eventoAtual && mundo -> ativo == 1)
    {

        // Atualiza o relógio da struct mundo
        mundo -> relogio = eventoAtual -> tempo;

        // Escolhe qual evento chamar baseado no tipo do evento retirado
        switch(tipoAtual) {
            case 0: evento_chega(mundo, eventoAtual); break;
            case 1: evento_espera(mundo, eventoAtual); break;
            case 2: evento_desiste(mundo, eventoAtual); break;
            case 3: evento_avisa(mundo, eventoAtual); break;
            case 4: evento_entra(mundo, eventoAtual); break;
            case 5: evento_sai(mundo, eventoAtual); break;
            case 6: evento_viaja(mundo, eventoAtual); break;
            case 7: evento_morre(mundo, eventoAtual); break;
            case 8: evento_missao(mundo, eventoAtual); break;
            case 9: evento_fim(mundo); break;
            default: 
                printf("Tipo de evento desconhecido: %d\n", tipoAtual);
                break;
        }

        // Libera a memória do evento previamente retirado da LEF
       free(eventoAtual);

        // Obtem o próximo evento, caso o mundo ainda esteja ativo
        if (mundo -> ativo == 1)
            eventoAtual = fprio_retira(mundo -> lef, &tipoAtual, &prioAtual);
    }
}

void destroi_mundo(struct mundo *mundo)
{
    struct evento *ev;
    int tipo, prio, i;
    
    // Verifica se o mundo é válido antes de tentar destruir
    if (!mundo)
        return;
    
    // Libera memória de todos os heróis
    for (i = 0; i < N_HEROIS; i++)
    {
        if (mundo -> herois[i])
        {
            // Destroi o conjunto de habilidades do herói
            if (mundo -> herois[i] -> habilidades)
                cjto_destroi(mundo -> herois[i] -> habilidades);
            
            // Libera a estrutura do herói
            free(mundo -> herois[i]);
        }
    }
    
    // Libera memória de todas as bases
    for (i = 0; i < N_BASES; i++)
    {
        if (mundo -> bases[i])
        {
            // Destroi a fila de espera da base
            if (mundo -> bases[i] -> espera)
                fila_destroi(mundo -> bases[i] -> espera);
            
            // Destroi o conjunto de heróis presentes na base
            if (mundo -> bases[i] -> presentes)
                cjto_destroi(mundo -> bases[i] -> presentes);
            
            // Libera a estrutura da base
            free(mundo -> bases[i]);
        }
    }
    
    // Libera memória de todas as missões
    for (i = 0; i < N_MISSOES; i++)
    {
        if (mundo -> missoes[i])
        {
            // Destroi o conjunto de habilidades requeridas pela missão
            if (mundo -> missoes[i] -> habilidades)
                cjto_destroi(mundo -> missoes[i] -> habilidades);
            
            // Libera a estrutura da missão
            free(mundo -> missoes[i]);
        }
    }
    
    // Libera todos os eventos restantes na LEF
    if (mundo -> lef)
    {
        // Retira o primeiro evento da LEF
        ev = fprio_retira(mundo -> lef, &tipo, &prio);
        
        // Remove e libera cada evento até esvaziar a fila
        while (ev != NULL)
        {
            free(ev);
            ev = fprio_retira(mundo -> lef, &tipo, &prio);
        }

        // Destroi a estrutura da LEF
        fprio_destroi(mundo -> lef);
    }
    
    // Libera a estrutura principal do mundo
    free(mundo);
}