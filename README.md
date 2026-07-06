# TheBoys2025
# The Boys — Simulação a Eventos Discretos em C

Simulador de um mundo com heróis, bases e missões, inspirado (livremente) na série *The Boys*, implementado em **C** utilizando **Simulação a Eventos Discretos (SED)**.

> Projeto desenvolvido na disciplina **CI1001 — Programação 1**, da **UFPR** (Universidade Federal do Paraná).

## 📋 Sobre o projeto

O programa simula, minuto a minuto, um ano inteiro (525.600 minutos) da dinâmica de um mundo fictício:

- **Heróis** se deslocam entre **bases** espalhadas por um mapa (plano cartesiano), cada uma com lotação máxima e fila de espera controlada por um "porteiro".
- **Missões** surgem em locais aleatórios, exigindo conjuntos específicos de habilidades. Elas são atendidas pela equipe da base mais próxima que, em conjunto, possua todas as habilidades necessárias.
- Heróis ganham **experiência** ao participar de missões cumpridas.
- Quando nenhuma base tem uma equipe apta, um herói pode usar um **Composto V** para adquirir as habilidades faltantes, ao custo da própria vida.

Ao final da simulação, o programa apresenta estatísticas detalhadas: número de missões cumpridas, taxa de mortalidade dos heróis, tentativas médias por missão, ocupação das bases, entre outras.

## 🧠 Conceitos aplicados

O núcleo do projeto é uma **Simulação a Eventos Discretos (SED)**: o estado do mundo evolui através de uma sequência de eventos agendados no tempo, processados em ordem cronológica por meio de uma **Lista de Eventos Futuros (LEF)**, implementada como uma fila de prioridades.

Principais estruturas de dados e algoritmos utilizados:

- **Fila de prioridades** (TAD) — implementa a LEF, ordenando eventos por instante de ocorrência.
- **Lista de inteiros** (TAD) — implementa as filas de espera de cada base.
- **Conjunto de inteiros** (TAD) — representa as habilidades de heróis e missões.
- **Números aleatórios** — para geração do mundo inicial (posições, habilidades, paciência, velocidade) e para decisões durante a simulação.
- **Alocação dinâmica de memória** e gerenciamento cuidadoso de recursos (validado com **Valgrind**).

### Eventos implementados

| Evento    | Descrição resumida                                              |
|-----------|-------------------------------------------------------------------|
| `CHEGA`   | Herói chega a uma base e decide esperar ou desistir               |
| `ESPERA`  | Herói entra na fila de espera da base                             |
| `DESISTE` | Herói desiste da base e viaja para outra                          |
| `AVISA`   | Porteiro processa a fila de espera, admitindo heróis              |
| `ENTRA`   | Herói entra na base e agenda sua saída                            |
| `SAI`     | Herói sai da base e viaja para um novo destino                    |
| `VIAJA`   | Herói se desloca entre bases (tempo calculado por distância/velocidade) |
| `MORRE`   | Herói morre (uso de Composto V em uma missão)                     |
| `MISSAO`  | Uma missão é disparada, buscando a base mais próxima apta a cumpri-la |
| `FIM`     | Encerra a simulação e imprime o relatório final                   |

## 🗂️ Estrutura do repositório

```
theboys/
├── theboys.c      # Programa principal: entidades, eventos e laço da simulação
├── conjunto.h/.c   # TAD Conjunto de Inteiros (habilidades)
├── fprio.h/.c      # TAD Fila de Prioridades (Lista de Eventos Futuros)
├── lista.h/.c      # TAD Lista de Inteiros (filas de espera das bases)
├── makefile        # Compilação e empacotamento do projeto
└── README.md
```

## ⚙️ Como compilar e executar

```bash
# compilar
make

# executar a simulação
./theboys

# gerando o pacote final (limpa binários e cria o .tgz)
make tgz
```

A compilação segue as flags `-Wall -Werror -Wextra -std=c99 -g`, garantindo código livre de warnings.

## 🛠️ Tecnologias

- **C (C99)**
- **Make** para automação da build
- **Valgrind** para verificação de vazamentos e erros de memória

## 🎓 Contexto

Projeto acadêmico desenvolvido para a disciplina de Programação 1 (CI1001) da UFPR. Compartilhado aqui como parte do meu portfólio.

## 👩‍💻 Autora

**Fernanda Louize Manhães Teles Domingues** 
