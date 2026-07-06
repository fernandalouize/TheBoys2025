// programa principal do projeto "The Boys - 2025/2"
// Autor: Fernanda Louize Manhães Teles Domingues, GRR 20253371

#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "inicializacoes.h"
#include "eventos.h"

// programa principal
int main ()
{
  struct mundo *mundoPrincipal; 


  // Srand aleatória baseada no tempo do computador
  srand(time(NULL));

  // Cria um ponteiro do novo mundo
  mundoPrincipal = cria_mundo();

  // Executa toda a LEF do mundo e 
  executa_lef(mundoPrincipal);

  // Destroi o mundo
  destroi_mundo(mundoPrincipal);

  return (0) ;
}

