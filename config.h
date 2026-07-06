#define T_INICIO 0 // Tempo de início da simulação
#define T_FIM_DO_MUNDO 525600 // Tempo final da simulação em minutos
#define N_TAMANHO_MUNDO 20000 // Tamanho do mundo em coordenadas
#define N_HABILIDADES 10 // Número total de habilidades diferentes disponíveis na simulacao
#define N_HEROIS (N_HABILIDADES * 5) // Número total de heróis na simulação
#define N_BASES (N_HEROIS / 5) // Número total de bases no mundo
#define N_MISSOES (T_FIM_DO_MUNDO / 100) // Número total de missões na simulação
#define N_COMPOSTOS_V (N_HABILIDADES * 3) // Número de doses de Composto V disponíveis