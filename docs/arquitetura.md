# Arquitetura

Este documento descreve como o simulador de substituição de páginas está
organizado: os módulos, as estruturas de dados, o fluxo de uma referência e as
decisões de projeto. Para compilar e executar, veja o
[README](../README.md).

## Visão geral

O projeto é escrito em C++23 e dividido em módulos CMake. A CLI e a TUI usam a
mesma simulação; as regras de memória ficam no `core`, que não depende das
interfaces. O alvo padrão compila ambas as interfaces.

```text
        cli (pager)        app (TUI, FTXUI)
             │                    │
             └─────────┬──────────┘
          ┌────────────┼─────────────┐
          ▼            ▼             ▼
          io       simulacao     algoritmos
          │            │         (fábrica)
          │            │             │
          └────────────┴──► core ◄───┘
```

As setas apontam do módulo que usa para o módulo usado. Em `app`, o executável
`pager_tui` usa a biblioteca `visualizacao`, que depende de `simulacao` e do
FTXUI. A CLI e a TUI dependem de `algoritmos` apenas para fornecer
`FabricaAlgoritmos::criar` à `Simulacao`; `simulacao` e `core` conhecem somente
a interface `IEstrategiaSubstituicao`.

| Módulo | Responsabilidade | Não faz |
|---|---|---|
| `core` | Estado dos quadros, aplicação das referências, métricas e contrato das estratégias. | Não conhece algoritmos concretos nem interfaces. |
| `algoritmos` | Implementa FIFO, LRU, Ótimo, Clock, NRU, LFU, MFU e a fábrica. | Não altera o estado da memória; retorna decisões de substituição. |
| `io` | Valida argumentos de execução e converte o arquivo de trace em referências tipadas. | Não executa a simulação. |
| `simulacao` | Percorre o trace, oferece operações de navegação e mantém o histórico dos passos. | Não imprime nem desenha a interface. |
| `cli` | Configura e executa a simulação; imprime os passos no modo detalhado e o resumo. | Não implementa regras de substituição. |
| `app` | Liga os controles da TUI à simulação e monta a tela com os componentes de `visualizacao`. | Não altera os quadros diretamente. |
| `visualizacao` | Desenha os quadros, os destaques, as métricas e os detalhes da referência usando FTXUI. | Não decide qual página substituir. |

`core`, `algoritmos`, `io`, `simulacao` e `visualizacao` são bibliotecas
estáticas. Os executáveis `pager` e `pager_tui` são as interfaces CLI e TUI.

## Estruturas de dados

Uma `ReferenciaPagina` contém o número da página e o tipo de acesso, leitura
(`R`) ou escrita (`W`). A CLI e a TUI compartilham a mesma sequência de
referências e o mesmo estado de memória.

Cada `Quadro` representa um quadro físico. A posição no vetor de quadros é seu
índice; uma página opcional vazia indica que o quadro está livre.

| Campo de `Quadro` | Uso |
|---|---|
| `pagina` | Página residente; `std::nullopt` indica quadro livre. A página `0` é válida. |
| `bit_referencia` (R) | Ativado em todo acesso; usado por Clock e NRU. |
| `bit_modificacao` (M) | Ativado em escritas; uma evicção com M ativo conta como escrita em disco. |
| `ordem_carregamento` | Ordem de carga da página; usada por FIFO e como critério de desempate em todos os algoritmos. |
| `ultimo_acesso` | Passo do acesso mais recente; usado por LRU. |
| `acessos_desde_carga` | Número de acessos à página desde que foi carregada; usado por LFU e MFU. |

`EstadoMemoria` reúne os quadros, as estatísticas acumuladas, o total de
referências processadas, a próxima ordem de carregamento e a posição do
ponteiro Clock. O índice atual do trace é derivado do número de referências
processadas.

`ResultadoPasso` registra o resultado de uma referência: acerto ou falta,
quadro afetado, páginas carregada e removida quando aplicável, escrita em
disco e ajustes solicitados pela estratégia. `ResultadoExecucao` reúne as
estatísticas finais e o conjunto residente na ordem dos quadros.

## O core

O `GerenciadorMemoria` é responsável por aplicar cada referência e atualizar o
estado e as métricas. A estratégia concreta é recebida pelo construtor como
`std::unique_ptr<IEstrategiaSubstituicao>`, mantendo o `core` independente das
implementações em `algoritmos`.

Quando todos os quadros estão ocupados, o gerenciador chama
`escolher_vitima`. A estratégia recebe um `ContextoSubstituicao` com o estado
atual, o trace completo e o índice da referência corrente; ela retorna uma
decisão sem alterar o estado. Depois de carregar a página, o gerenciador chama
`finalizar_referencia`, que permite ajustes posteriores, como o reset periódico
do bit R em NRU.

### Algoritmos

| Algoritmo | Critério de substituição |
|---|---|
| FIFO | Página carregada há mais tempo. |
| LRU | Página usada há mais tempo. |
| Ótimo (`opt`) | Página cujo próximo uso está mais distante, ou que não será mais usada. |
| Clock | Varredura circular com segunda chance para páginas com bit R ativo. |
| NRU | Menor classe `2·R + M`; o bit R de todas as páginas é zerado após cada quarta referência. |
| LFU | Página com menos acessos desde a carga. |
| MFU | Página com mais acessos desde a carga. |

Quando mais de uma página pode ser a vítima, todas as estratégias removem a que
está residente há mais tempo, isto é, a de menor `ordem_carregamento`.

As estratégias consultam o estado por referência constante. As alterações
necessárias, como zerar bits ou avançar o ponteiro Clock, são devolvidas ao
gerenciador junto com a decisão e aplicadas por ele.

## Fluxo de uma referência

```text
trace + estado atual
        │
        ▼
GerenciadorMemoria ──► acerto ou falta
        │                    │
        │                    └── quadros ocupados: IEstrategiaSubstituicao
        ▼
atualiza quadro, bits e métricas
        │
        ▼
ResultadoPasso
```

1. O gerenciador consulta o quadro correspondente. Em um acerto, atualiza os
   metadados do acesso.
2. Em uma falta, procura o quadro livre de menor índice. Se todos estiverem
   ocupados, pede à estratégia a página vítima e aplica os ajustes retornados.
3. Ao remover uma página com o bit M ativo, contabiliza uma escrita em disco.
   Em seguida, carrega a nova página e atualiza os contadores.
4. A estratégia recebe a chamada de finalização, inclusive após acertos. O
   gerenciador devolve o resultado do passo.

Se ocorrer uma exceção durante o passo, a Simulacao restaura o snapshot salvo antes dele e relança o erro: o passo é aplicado por inteiro ou não é aplicado.

A taxa de faltas é calculada a partir do total de referências e faltas; antes
do primeiro acesso, seu valor é zero.

## Interfaces e navegação

### CLI

A CLI interpreta `--algo`, `--frames` e `--trace`, e opcionalmente
`--verbose`. Ela cria a `Simulacao`, fornece `FabricaAlgoritmos::criar` para
construir a estratégia e imprime o resumo ao final. No modo detalhado, imprime
também o estado dos quadros após cada referência.

### TUI

A TUI recebe os mesmos argumentos e usa as mesmas classes `Simulacao` e
`GerenciadorMemoria` da CLI. Os controles chamam `avancar()`, `voltar()`,
`executar_tudo()` e `reiniciar()`; a camada `visualizacao` renderiza os dados
da simulação com FTXUI. Rolagem e saída da tela são tratadas pela interface.

## Padrões e decisões de projeto

### Strategy e Factory

`IEstrategiaSubstituicao` define `escolher_vitima` e
`finalizar_referencia`. As sete estratégias implementam esse contrato no módulo
`algoritmos`. `FabricaAlgoritmos::criar` converte o
`AlgoritmoSubstituicao` selecionado em uma estratégia concreta.

A CLI e a TUI são o ponto de composição do programa: escolhem
`FabricaAlgoritmos::criar` e a injetam na construção da `Simulacao`, que a usa
para criar a estratégia entregue ao gerenciador. Assim, `simulacao` e `core`
dependem apenas da interface `IEstrategiaSubstituicao`, e adicionar um
algoritmo exige mudanças somente em `algoritmos`, no enum
`AlgoritmoSubstituicao` e na leitura de `--algo`, sem alterar as interfaces.

### Memento — voltar passos

Antes de cada avanço, `HistoricoSimulacao` guarda uma cópia completa do
`EstadoMemoria` e associa a ela o resultado do passo. `voltar()` restaura o
snapshot anterior; `reiniciar()` restaura o estado inicial e limpa o histórico.
Como o snapshot contém os metadados dos quadros, as estatísticas e o ponteiro
Clock, avançar novamente reproduz a simulação a partir do mesmo estado.

O custo do histórico cresce com o produto do número de passos pelo número de
quadros. Para os traces e tamanhos de simulação previstos, a cópia completa
mantém o retorno simples e restaura todos os dados necessários.

## Organização do código

```text
core/        estado, quadros, métricas e contrato das estratégias
algoritmos/  estratégias de substituição e fábrica
io/          argumentos de execução e leitura de traces
simulacao/   execução do trace e histórico navegável
cli/         interface de linha de comando
app/         inicialização e controles da TUI
docs/        documentação e análise dos experimentos
traces/      sequências de referências de exemplo
```
