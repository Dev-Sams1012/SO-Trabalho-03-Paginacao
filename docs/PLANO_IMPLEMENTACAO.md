# Plano de implementação — Simulador de Substituição de Páginas

> Plano de trabalho para desenvolvimento em dupla. A proposta reaproveita a organização modular, a direção das dependências e as decisões arquiteturais do simulador de alocação de memória, adaptando-as ao problema de paginação. As etapas paralelas dependem de contratos definidos previamente para reduzir conflitos de integração.

**Repositório:** [Dev-Sams1012/SO-Trabalho-03-Paginacao](https://github.com/Dev-Sams1012/SO-Trabalho-03-Paginacao)\
**Referência arquitetural:** [SO-Trabalho-02-Alocacao-de-Memoria](https://github.com/Dev-Sams1012/SO-Trabalho-02-Alocacao-de-Memoria)  
**Linguagem proposta:** C++23  
**Build:** CMake  
**Interface obrigatória:** CLI  
**Visualização bônus proposta:** TUI com FTXUI  
**Equipe:** Samuel Augusto de Abreu e Jonathan Duarte Uchoa

---

## 1. Escopo e premissas

O sistema deverá simular a substituição de páginas a partir de um arquivo `.trace`, usando um número de frames e um algoritmo informados na linha de comando. A implementação deve contemplar:

- FIFO, LRU, Ótimo, Segunda Chance/Clock, NRU, LFU e MFU;
- referências de leitura (`R`) e escrita (`W`), com leitura como acesso padrão quando o tipo não for informado;
- contagem de faltas de página, taxa de faltas, evicções e escritas em disco;
- conjunto residente final, apresentado por índice de frame;
- modo `--verbose`, com o estado dos frames após cada referência;
- opcionalmente, uma visualização interativa que permita avançar e voltar na sequência de referências.

### Premissas de implementação

1. **C++23 e CMake:** a linguagem é livre no enunciado, mas C++23 mantém a consistência com o projeto de alocação de memória e permite reutilizar o mesmo padrão de organização.
2. **CLI como requisito principal:** o executável deve aceitar `--algo`, `--frames`, `--trace` e `--verbose`, conforme a interface do enunciado. A TUI será um alvo separado e opcional.
3. **Um algoritmo por execução:** o algoritmo é escolhido na inicialização e permanece o mesmo durante toda a sequência de referências.
4. **Estratégias sem estado interno mutável:** os metadados necessários aos algoritmos ficam no estado da simulação. Isso permite que o histórico restaure integralmente o comportamento ao voltar um passo.
5. **Estado completo:** a fotografia usada pelo histórico deve incluir páginas, bits R/M, contadores por página, tempos de acesso, ponteiro Clock, contadores de referências e estatísticas.
6. **Sem dependência da GUI no núcleo:** o `core` e os algoritmos devem compilar mesmo quando a TUI estiver desabilitada.

O repositório de paginação é considerado novo; portanto, o plano parte de uma estrutura inicial vazia. O repositório de alocação é uma referência de arquitetura, não uma dependência de código.

---

## 2. Organização pretendida

A estrutura segue a divisão do projeto de alocação: `core`, módulo de estratégias, `io`, `simulacao`, `cli` e `app`. O módulo `alocadores` passa a ser `algoritmos`, pois sua responsabilidade será escolher a página vítima, e não localizar buracos de memória.

```text
SO-Trabalho-03-Paginacao/
├── CMakeLists.txt
├── README.md
├── .clangd
├── .gitignore
├── core/
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── gerenciador_memoria.hpp
│   │   ├── i_estrategia_substituicao.hpp
│   │   ├── modelos/
│   │   │   ├── algoritmo_substituicao.hpp
│   │   │   ├── estado_memoria.hpp
│   │   │   ├── quadro.hpp
│   │   │   ├── referencia_pagina.hpp
│   │   │   └── tipo_acesso.hpp
│   │   ├── contexto_substituicao.hpp
│   │   └── resultados/
│   │       ├── estatisticas_paginacao.hpp
│   │       ├── resultado_atualizacao_estrategia.hpp
│   │       ├── resultado_escolha_vitima.hpp
│   │       └── resultado_passo.hpp
│   └── src/
│       ├── gerenciador_memoria.cpp
│       └── operacoes/
│           ├── processamento_referencia.cpp
│           └── calculo_estatisticas.cpp
├── algoritmos/
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── fabrica_algoritmos.hpp
│   │   ├── fifo.hpp
│   │   ├── lru.hpp
│   │   ├── otimo.hpp
│   │   ├── clock.hpp
│   │   ├── nru.hpp
│   │   ├── lfu.hpp
│   │   └── mfu.hpp
│   └── src/
│       ├── fabrica_algoritmos.cpp
│       ├── fifo.cpp
│       ├── lru.cpp
│       ├── otimo.cpp
│       ├── clock.cpp
│       ├── nru.cpp
│       ├── lfu.cpp
│       └── mfu.cpp
├── io/
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── argumentos_execucao.hpp
│   │   └── leitor_trace.hpp
│   └── src/
│       ├── argumentos_execucao.cpp
│       └── leitor_trace.cpp
├── simulacao/
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── simulacao.hpp
│   │   ├── historico_simulacao.hpp
│   │   └── resultado_execucao.hpp
│   └── src/
│       ├── simulacao.cpp
│       └── historico_simulacao.cpp
├── cli/
│   ├── CMakeLists.txt
│   └── src/
│       └── main.cpp
├── app/
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── destaques.hpp
│   │   ├── visualizacao_frames.hpp
│   │   ├── painel_estatisticas.hpp
│   │   └── tela_principal.hpp
│   └── src/
│       ├── main.cpp
│       ├── destaques.cpp
│       ├── visualizacao_frames.cpp
│       ├── painel_estatisticas.cpp
│       └── tela_principal.cpp
├── tests/
│   ├── core/
│   ├── algoritmos/
│   ├── io/
│   └── integracao/
├── traces/
│   ├── silberschatz2001.trace
│   ├── belady.trace
│   └── escritas.trace
└── docs/
    ├── arquitetura.md
    ├── PLANO_IMPLEMENTACAO.md
    └── analise_experimentos.md
```

Os arquivos devem ser criados à medida que cada etapa começar; não é necessário adicionar headers e fontes vazios no primeiro commit. Funções auxiliares usadas somente dentro de um módulo podem ficar em `src/`, sem fazer parte da API pública.

### Responsabilidade de cada módulo

| Módulo | Responsabilidade | Não deve fazer |
|---|---|---|
| `core` | Modelar frames, páginas residentes, estado da simulação, processamento de referências e métricas. | Conhecer classes concretas dos algoritmos, argumentos textuais ou componentes da TUI. |
| `algoritmos` | Implementar FIFO, LRU, Ótimo, Clock, NRU, LFU e MFU, além da Factory. | Carregar arquivos, imprimir resultados ou modificar diretamente o estado da memória. |
| `io` | Interpretar argumentos da CLI e carregar/validar arquivos `.trace`. | Executar a simulação ou decidir páginas vítimas. |
| `simulacao` | Coordenar a sequência de referências, executar um passo, manter histórico e permitir voltar/reiniciar. | Desenhar frames ou imprimir a saída final. |
| `cli` | Montar a execução a partir dos argumentos e apresentar resumo e modo verbose. | Reimplementar regras de substituição ou métricas. |
| `app` | TUI opcional: mostrar frames, página atual, alterações, estatísticas e controles. | Escolher vítimas, alterar bits ou atualizar métricas por conta própria. |
| `tests` | Testes unitários e de integração dos módulos. | Ser dependência do executável de produção. |
| `traces` | Arquivos de referência de exemplo e os traços fornecidos no enunciado. | Conter lógica de execução. |
| `docs` | Arquitetura, plano, decisões e análise dos experimentos. | Substituir o README com instruções de compilação e uso. |

### Direção das dependências

A regra é manter as dependências apontadas para o núcleo. O `core` define a interface Strategy, mas não conhece as implementações concretas. A Factory fica em `algoritmos` e é injetada na montagem da simulação.

```text
algoritmos ─────────► core
io ─────────────────► core (modelos de referência)
simulacao ──────────► core + algoritmos
cli ────────────────► io + simulacao
app ────────────────► io + simulacao
```

A TUI e a CLI reutilizam a mesma `Simulacao`. O CMake deve refletir essa direção, sem dependências circulares. A biblioteca `core` não deve depender de FTXUI.

---

## 3. Modelagem do domínio

### 3.1 Referência de página

Cada linha válida do arquivo `.trace` será convertida em uma estrutura tipada. A camada `io` interpreta o texto; as demais camadas trabalham apenas com esse tipo.

```cpp
enum class TipoAcesso {
  leitura,
  escrita
};

struct ReferenciaPagina {
  std::size_t pagina{0};
  TipoAcesso acesso{TipoAcesso::leitura};
};
```

Uma linha sem `R` ou `W` representa leitura. Comentários e linhas vazias não geram referências.

### 3.2 Quadro e metadados

Cada posição da memória física é um frame fixo. O frame pode estar vazio ou conter uma página e seus metadados:

```cpp
struct Quadro {
  std::optional<std::size_t> pagina;
  bool bit_referencia{false};
  bool bit_modificacao{false};
  std::size_t ordem_carregamento{0};
  std::size_t ultimo_acesso{0};
  std::size_t acessos_desde_carga{0};
};
```

Os campos atendem aos diferentes algoritmos:

| Campo | Utilização |
|---|---|
| `pagina` | Identifica a página residente; `nullopt` representa frame livre. |
| `bit_referencia` (R) | Usado pelo Clock e NRU; é ativado no carregamento e em todo acesso. |
| `bit_modificacao` (M) | É ativado em uma escrita (`W`) e indica que a página precisa ser escrita em disco quando for removida. |
| `ordem_carregamento` | Idade da residência; usada em FIFO e nos desempates previstos no enunciado. |
| `ultimo_acesso` | Instante lógico do acesso mais recente; usado por LRU. |
| `acessos_desde_carga` | Frequência desde que a página entrou; usado por LFU e MFU. |

A contagem de LFU/MFU começa em 1 quando a página é carregada, pois a referência que provocou a falta já é um acesso à página. Cada acerto posterior incrementa o contador. O contador é reiniciado quando a página é removida, uma vez que o novo carregamento cria uma nova residência.

### 3.3 Estado restaurável

O `EstadoMemoria` deve conter tudo que influencia o resultado das próximas referências:

```cpp
struct EstadoMemoria {
  std::vector<Quadro> quadros;
  EstatisticasPaginacao estatisticas;
  std::size_t referencias_processadas{0};
  std::size_t proxima_ordem_carregamento{1};
  std::size_t ponteiro_clock{0};
};
```

A representação acima é conceitual; os tipos e nomes finais podem ser ajustados na definição dos headers. O ponto obrigatório é que o snapshot preserve:

- conteúdo e metadados de todos os frames;
- estatísticas acumuladas;
- contador/instante lógico de referências;
- próxima ordem de carregamento;
- ponteiro do Clock.

O instante para LRU pode ser derivado de `referencias_processadas`, desde que a implementação mantenha uma convenção única e restaure esse contador. O contador de NRU também pode ser derivado do total de referências, pois o reset ocorre a cada quatro acessos.

### 3.4 Estatísticas e resultados

`EstatisticasPaginacao` deve registrar pelo menos:

- total de referências;
- faltas de página;
- evicções;
- escritas em disco.

A taxa de faltas é calculada como `faltas / referências * 100`. Deve ser tratada a situação sem referências para evitar divisão por zero. Não é necessário armazenar a taxa se ela puder ser calculada a partir dos contadores.

Cada processamento também deve gerar um `ResultadoPasso`, independente da TUI, com informações suficientes para explicar a transição:

- referência processada e índice do passo;
- acerto ou falta;
- frame utilizado;
- página carregada, se houver;
- página removida, se houver;
- indicação de escrita em disco;
- frames examinados pela estratégia;
- frames cujos bits R foram zerados durante a escolha, quando aplicável;
- informações auxiliares para explicar a decisão do algoritmo (por exemplo, classe NRU ou contador LFU/MFU).

A TUI usa esse resultado para destacar alterações sem precisar recalcular o algoritmo.

---

## 4. Responsabilidades do core e contratos

### 4.1 `GerenciadorMemoria`

O `GerenciadorMemoria` é a fachada do `core` e a única classe autorizada a modificar o estado dos frames. Ele deve centralizar o fluxo comum de uma referência:

1. incrementar o total de referências;
2. procurar a página nos frames;
3. em caso de acerto, atualizar os metadados do acesso;
4. em caso de falta, incrementar faltas e procurar o menor índice de frame livre;
5. se não houver frame livre, solicitar à estratégia a escolha da vítima;
6. aplicar as alterações indicadas pela estratégia;
7. contabilizar evicção e eventual escrita em disco;
8. carregar a nova página e atualizar seus metadados;
9. chamar `finalizar_referencia()` e aplicar os ajustes devolvidos pela estratégia;
10. devolver o `ResultadoPasso`.

O gerente não deve conter `if/else` específico para FIFO, LRU, Clock etc. A variação é delegada à estratégia: escolha da vítima e, quando necessário, ajustes posteriores à referência.

### 4.2 Interface Strategy

A interface deve ficar no `core`, junto dos tipos que ela recebe e do componente que a utiliza. As implementações concretas ficam em `algoritmos`.

Contrato conceitual:

```cpp
class IEstrategiaSubstituicao {
public:
  virtual ~IEstrategiaSubstituicao() = default;

  virtual ResultadoEscolhaVitima escolher_vitima(
      const ContextoSubstituicao& contexto) const = 0;

  virtual ResultadoAtualizacaoEstrategia finalizar_referencia(
      const ContextoSubstituicao& contexto) const { return {}; }
};
```

`ContextoSubstituicao` deve fornecer leitura do estado atual, a sequência completa de referências e o índice da referência corrente. A sequência completa é necessária para o algoritmo Ótimo consultar os próximos usos. O hook `finalizar_referencia()` é chamado depois de atualizar o frame da referência corrente; por padrão, não faz nada. O NRU o sobrescreve para solicitar os resets periódicos do bit R.

`ResultadoEscolhaVitima` deve informar, no mínimo, o índice da vítima e os frames examinados. Para suportar Clock e a visualização, deve também permitir informar quais bits R serão zerados durante a varredura e qual será o novo ponteiro Clock. `ResultadoAtualizacaoEstrategia` representa ajustes posteriores à referência; para NRU, contém os índices dos frames cujo bit R deve ser zerado quando o contador atingir um múltiplo de quatro. Os detalhes específicos podem ser representados por uma lista de informações tipadas ou por campos opcionais, desde que não dependam da TUI.

**Regra de encapsulamento:** as estratégias recebem um contexto somente de leitura e não alteram `EstadoMemoria`. Elas calculam decisões e ajustes; o `GerenciadorMemoria` aplica os resultados. No Clock, a estratégia simula a varredura sobre uma cópia local dos bits R e devolve quais frames devem ser zerados. No NRU, o hook devolve os frames a resetar depois da 4ª, 8ª, 12ª referência etc. Assim, o gerente não precisa conter condicionais específicas para os algoritmos.

### 4.3 Factory e inversão de dependência

`FabricaAlgoritmos::criar(AlgoritmoSubstituicao)` converte o enum para a implementação concreta e retorna `std::unique_ptr<IEstrategiaSubstituicao>`.

A montagem do programa injeta a Factory no componente que precisa criar a estratégia, seguindo o padrão já usado no projeto de alocação. Assim, `core` conhece somente `IEstrategiaSubstituicao`, nunca `FIFO`, `LRU`, `Clock` ou as outras classes concretas.

O enum interno pode usar nomes em português, por exemplo `AlgoritmoSubstituicao::otimo`, enquanto a CLI aceita os identificadores exigidos pelo enunciado: `fifo`, `lru`, `opt`, `clock`, `nru`, `lfu` e `mfu`.

---

## 5. Regras dos algoritmos e atualização de estado

As regras abaixo devem ser implementadas uma única vez e cobertas por testes. A lógica de atualização comum fica no `GerenciadorMemoria`; as estratégias apenas selecionam a vítima.

| Algoritmo | Critério de escolha | Metadados necessários |
|---|---|---|
| FIFO | Remove a página carregada há mais tempo. | `ordem_carregamento`. |
| LRU | Remove a página cujo último acesso ocorreu há mais tempo. | `ultimo_acesso`. |
| Ótimo (`opt`) | Remove a página cujo próximo uso está mais distante; páginas sem uso futuro têm prioridade. | Trace completo e índice atual. |
| Clock | Percorre os frames circularmente a partir do ponteiro. Zera R quando encontra 1 e avança até encontrar R = 0. | `bit_referencia` e `ponteiro_clock`. |
| NRU | Escolhe a página da menor classe `2 * R + M`. | Bits R e M. |
| LFU | Remove a página com menor número de acessos desde o carregamento. | `acessos_desde_carga`. |
| MFU | Remove a página com maior número de acessos desde o carregamento. | `acessos_desde_carga`. |

### Regras comuns de processamento

- Uma página nova ocupa sempre o frame livre de menor índice.
- Só existe evicção quando todos os frames estão ocupados.
- O bit R vale 1 quando a página é carregada e em todo novo acesso.
- O bit M passa a 1 quando há acesso `W` e permanece ativado durante a residência da página.
- Cada evicção de página com M = 1 incrementa escritas em disco. Páginas modificadas ainda residentes ao final não geram escrita.
- O conjunto residente final deve preservar a posição de cada página: frame 0, frame 1, frame 2 etc.
- Se uma estratégia tiver candidatos equivalentes pelo seu critério, deve ser aplicado o desempate indicado no enunciado: remover a página residente há mais tempo. No Clock, a varredura circular e o primeiro R = 0 encontrado definem a escolha, conforme o procedimento específico do algoritmo.

### Cuidados específicos

**Clock:** o ponteiro começa no frame 0, só se move durante evicções e, depois de encontrar a vítima, avança uma posição circular. Carregar páginas em frames livres não move o ponteiro. O novo frame recebe R = 1.

**NRU:** o bit R de todas as páginas residentes é zerado após a 4ª, 8ª, 12ª referência etc. O reset ocorre depois de processar a referência correspondente. O bit M não é zerado por esse procedimento.

**LFU/MFU:** o contador é reiniciado quando uma página é removida. Uma página recém-carregada começa com contador 1, e cada acerto incrementa o contador.

**Ótimo:** a busca do próximo uso deve começar depois da referência corrente. Se uma página não aparecer novamente, seu próximo uso é considerado infinito. Havendo empate entre páginas com a mesma distância, aplicar a regra de desempate do enunciado.

---

## 6. IO, execução e interfaces

### 6.1 Leitura dos argumentos

O módulo `io` transforma os argumentos da linha de comando em uma estrutura `ArgumentosExecucao`, validando:

- algoritmo informado e pertencente ao conjunto aceito;
- quantidade de frames inteira e maior ou igual a 1;
- presença do caminho do `.trace`;
- presença ou ausência da opção `--verbose`;
- opções desconhecidas, argumentos ausentes ou valores inválidos.

A CLI deve respeitar a interface do enunciado:

```bash
./pager --algo lru --frames 3 --trace traces/silberschatz2001.trace
./pager --algo lru --frames 3 --trace traces/silberschatz2001.trace --verbose
```

O nome `pager` é recomendado para que o executável corresponda ao exemplo do enunciado. Caso o projeto adote outro nome, o README deve deixar a equivalência explícita.

### 6.2 Leitura do arquivo `.trace`

O `leitor_trace` converte o arquivo em `std::vector<ReferenciaPagina>`.

| Linha | Interpretação |
|---|---|
| `7` | Leitura da página 7. |
| `0 R` | Leitura da página 0. |
| `1 W` | Escrita na página 1. |
| `# comentário` | Ignorada. |
| Linha vazia | Ignorada. |

O parser deve rejeitar linhas com número de página inválido, tipo de acesso diferente de R/W ou campos extras. Erros devem indicar arquivo e número da linha para facilitar a correção. O parser não deve impor um trace fixo: qualquer arquivo válido fornecido pelo usuário precisa funcionar.

### 6.3 `simulacao`

A classe `Simulacao` recebe a configuração, o algoritmo e o vetor de referências. Sua API deve oferecer pelo menos:

- `avancar()`: processa a próxima referência;
- `voltar()`: restaura o estado anterior ao último passo;
- `reiniciar()`: retorna ao estado inicial;
- `executar_tudo()`: processa o restante da sequência;
- consultas ao estado atual, estatísticas, passo atual, total de passos, referência atual e resultado do último passo.

Cada referência representa exatamente um passo. Diferentemente do projeto de alocação, não há comandos textuais como `alloc` ou `defrag` para converter em `std::variant`; portanto, não é necessário reproduzir o parser de comandos nem adotar o padrão Command clássico. A própria `ReferenciaPagina` é a unidade tipada que a simulação executa.

### 6.4 Memento — histórico

O histórico guarda um snapshot completo do `EstadoMemoria` antes de cada referência, junto do `ResultadoPasso` correspondente quando necessário para a apresentação.

Ao voltar, a simulação restaura o snapshot anterior. Isso precisa restaurar não apenas as páginas, mas também bits R/M, timestamps, contadores LFU/MFU, ponteiro Clock, contadores globais e estatísticas. Depois de voltar e avançar novamente, o resultado deve ser idêntico ao da execução original.

Como o número de frames e o trace tendem a ser pequenos nos exercícios, copiar o estado completo por passo é uma solução simples e segura. Não implementar operações inversas específicas para cada algoritmo.

### 6.5 CLI e saída verbose

A CLI deve:

1. interpretar argumentos;
2. carregar o trace;
3. construir a estratégia pela Factory;
4. executar a simulação;
5. imprimir uma linha por referência quando `--verbose` estiver presente;
6. imprimir o resumo final.

O resumo deve conter algoritmo, quantidade de frames, referências, faltas, taxa de faltas, evicções, escritas em disco e conjunto residente final por frame.

No modo verbose, cada linha apresenta passo, referência, conteúdo de todos os frames e resultado (`acerto` ou `falta`). Em uma falta com evicção, deve indicar a página removida e, quando aplicável, a escrita em disco.

A apresentação textual deve ficar na camada `cli` (ou em formatadores do próprio módulo de interface), não dentro do `core`.

### 6.6 TUI opcional

A organização de `app` pode seguir o projeto de alocação e usar FTXUI. A TUI deve consultar a classe `Simulacao` e desenhar uma representação visual; não deve executar regras de substituição.

Elementos sugeridos:

- identificação do algoritmo, do trace e da quantidade de frames;
- frames numerados e páginas residentes;
- referência atual e tipo de acesso (R/W);
- destaque de acerto ou falta;
- indicação de página carregada, vítima removida e escrita em disco;
- informações da escolha da vítima (frames examinados e metadados relevantes);
- estatísticas atualizadas a cada passo;
- controles Avançar, Voltar, Executar tudo e Reiniciar.

Para cumprir o requisito de funcionar com qualquer entrada, a TUI deve receber os mesmos parâmetros `--algo`, `--frames` e `--trace` ou oferecer controles equivalentes para selecioná-los. O caminho mais simples é reutilizar a estrutura `ArgumentosExecucao`.

A compilação da CLI não deve baixar nem exigir FTXUI. Criar uma opção CMake, por exemplo `BUILD_TUI`, para desligar a interface visual quando necessário.

---

## 7. Padrões de projeto e decisões

### 7.1 Strategy — algoritmos de substituição

É o padrão principal. Os algoritmos têm o mesmo objetivo (escolher uma vítima), mas critérios diferentes. `IEstrategiaSubstituicao` define o contrato; FIFO, LRU, Ótimo, Clock, NRU, LFU e MFU implementam esse contrato.

As estratégias não removem páginas nem atualizam estatísticas. Elas apenas retornam a decisão e os dados de análise. Isso evita repetição de regras comuns e permite que CLI e TUI utilizem os mesmos resultados.

### 7.2 Factory — criação das estratégias

`FabricaAlgoritmos` converte `AlgoritmoSubstituicao` em uma implementação concreta. O restante do sistema recebe a abstração, sem conhecer os tipos concretos.

### 7.3 Memento — voltar passos

`EstadoMemoria` é o snapshot restaurável. `HistoricoSimulacao` guarda as fotografias anteriores a cada referência. Como os metadados dos algoritmos fazem parte do estado, o retorno mantém a execução determinística.

### 7.4 Command — não utilizar a forma clássica

O trabalho não tem uma lista de comandos como o simulador de alocação. Sua entrada é uma sequência de referências de página. Não há benefício em criar uma hierarquia de objetos `Comando` com `executar()` e `desfazer()`: a referência é um dado tipado e o Memento resolve o retorno.

### 7.5 Observer — não implementar inicialmente

A TUI pode consultar a `Simulacao` depois de cada ação, como no projeto de alocação. Observer só deve ser considerado se a atualização dos componentes ficar excessivamente acoplada ao controlador da tela.

---

## 8. Contratos que precisam ser combinados antes do trabalho paralelo

Antes de implementar os módulos em branches separadas, definir e revisar juntos:

1. **Tipos de entrada:** tipo numérico de página e representação de leitura/escrita.
2. **Frame livre:** usar `std::optional` para representar ausência de página, sem reservar um número de página como sentinela.
3. **Metadados comuns:** nomes e convenção de atualização de R, M, ordem de carregamento, último acesso e frequência desde a carga.
4. **Tempo lógico:** definir se timestamps usam índice da referência ou contador incremental; manter a mesma convenção em todos os algoritmos.
5. **Clock:** retorno da estratégia precisa indicar vítima, frames examinados, bits R zerados e novo ponteiro.
6. **NRU:** fixar o reset de R depois de processar cada 4ª referência, mantendo M.
7. **LFU/MFU:** confirmar que o primeiro acesso (o carregamento) inicializa o contador em 1.
8. **Resultado do passo:** definir dados suficientes para verbose e TUI sem fazer o `core` depender de FTXUI.
9. **Hook da estratégia:** definir o retorno de `finalizar_referencia()` para resets do NRU sem colocar regras específicas no gerente.
10. **Snapshot:** confirmar que o estado armazena todo metadado que altera decisões futuras.
11. **Factory:** definir a assinatura de criação e como ela será injetada no `GerenciadorMemoria`/`Simulacao`.
12. **Parser:** decidir se `r`/`w` minúsculos serão aceitos além de `R`/`W`; se aceitos, normalizar no `io`.
13. **FTXUI:** escolher a mesma abordagem de integração do projeto de alocação e manter `BUILD_TUI=OFF` funcional.

Não iniciar módulos dependentes com contratos provisórios. Os headers públicos do `core` devem ser integrados antes do desenvolvimento paralelo.

### Decisões consolidadas na Etapa 2

- O índice do trace começa em 0. O passo apresentado e o tempo lógico de último acesso usam índice + 1. A ordem de carregamento começa em 1.
- O leitor aceita `R` e `W` maiúsculos. Uma referência sem tipo explícito é uma leitura.
- A CLI e a TUI fornecem `FabricaAlgoritmos::criar` à montagem de `Simulacao`, que transfere a estratégia criada a `GerenciadorMemoria`.
- O módulo opcional procura FTXUI 6 instalado e usa `FetchContent` com a versão `v6.1.9` quando necessário. Com `BUILD_TUI=OFF`, a configuração da CLI não passa pelo módulo `app`.

O [documento de arquitetura](arquitetura.md) descreve os modelos e os contratos resultantes.

---

## 9. Plano de commits e divisão da dupla

Os commits abaixo partem de um repositório novo. A numeração é apenas uma ordem sugerida; pode ser ajustada conforme o histórico real. Branches paralelas devem partir depois que os contratos comuns estiverem integrados.

### Commit 1 — `docs: adiciona plano de implementação`

**Responsável:** Samuel  
**Entrega:** adicionar este documento em `docs/PLANO_IMPLEMENTACAO.md`.

### Commit 2 — `build: cria estrutura modular do projeto`

**Responsáveis:** Samuel e Jonathan — trabalho conjunto.

- Criar o CMake raiz e os módulos `core`, `algoritmos`, `io`, `simulacao` e `cli`.
- Criar o alvo `pager` na CLI.
- Adicionar `app` como alvo opcional, controlado por `BUILD_TUI`.
- Preparar `tests/` e ativar CTest.
- Configurar C++23, `compile_commands.json`, avisos do compilador e `.gitignore`.
- Garantir que `cmake -S . -B build -DBUILD_TUI=OFF` configure sem buscar FTXUI.

**Critério de conclusão:** a estrutura configura e compila os alvos básicos, ainda que algumas implementações estejam em construção. O núcleo deve compilar sem a TUI.

### Commit 3 — `feat(core): define modelos e contratos de substituição`

**Responsáveis:** Samuel e Jonathan — revisão conjunta.

- Criar `TipoAcesso`, `ReferenciaPagina`, `Quadro`, `EstadoMemoria` e `AlgoritmoSubstituicao`.
- Criar `EstatisticasPaginacao`, `ResultadoEscolhaVitima` e `ResultadoPasso`.
- Definir `ContextoSubstituicao` e `IEstrategiaSubstituicao`.
- Definir a API pública do `GerenciadorMemoria` e da Factory.
- Registrar as convenções de timestamp, ordem de carregamento, bits R/M e contador LFU/MFU.

**Critério de conclusão:** os headers compilam e todos concordam com os contratos antes da implementação dos algoritmos.

### Commit 4A — `feat(core): implementa processamento de referências e métricas`

**Responsável:** Samuel.  
**Pode ocorrer em paralelo com o Commit 4B, após o Commit 3.**

- Implementar inicialização com N frames vazios.
- Implementar detecção de acerto e falta.
- Em falta, selecionar o menor frame livre antes de solicitar uma vítima.
- Integrar a chamada à interface `IEstrategiaSubstituicao` quando todos os frames estiverem ocupados.
- Aplicar as decisões retornadas pela estratégia, sem mover a lógica específica de escolha para o gerente.
- Atualizar R/M, ordem de carregamento, último acesso e contador de acessos.
- Contabilizar referências, faltas, evicções e escritas em disco.
- Implementar taxa de faltas e conjunto residente final.
- Criar testes do fluxo comum, frames livres, acertos, faltas e páginas modificadas.

### Commit 4B — `feat(algoritmos): implementa FIFO e LRU`

**Responsável:** Jonathan.  
**Pode ocorrer em paralelo com o Commit 4A, após o Commit 3.**

- Implementar FIFO usando a ordem de carregamento.
- Implementar LRU usando o último acesso.
- Aplicar o desempate por página residente há mais tempo quando houver candidatos equivalentes.
- Retornar o índice da vítima e a sequência de frames examinados.
- Criar testes unitários para escolhas simples e empates.

### Commit 5A — `feat(algoritmos): implementa Ótimo, LFU e MFU`

**Responsável:** Samuel.  
**Pode ocorrer em paralelo com o Commit 5B, após o Commit 3 e a integração dos contratos.**

- Implementar Ótimo consultando as referências futuras do trace.
- Priorizar páginas que não serão mais acessadas.
- Implementar LFU pelo menor contador de acessos desde a carga.
- Implementar MFU pelo maior contador de acessos desde a carga.
- Aplicar o desempate previsto no enunciado.
- Criar testes para páginas sem próximo uso, empates, contadores após acertos e reinício após remoção.

### Commit 5B — `feat(algoritmos): implementa Clock, NRU e Factory`

**Responsável:** Jonathan.

- Implementar varredura circular do Clock a partir do ponteiro.
- Registrar frames examinados e bits R zerados durante a varredura.
- Atualizar o ponteiro somente em evicções e avançá-lo após a vítima.
- Implementar NRU com classe `2 * R + M`.
- Aplicar o reset de R depois da 4ª, 8ª, 12ª referência etc., pelo hook da estratégia.
- Implementar `FabricaAlgoritmos::criar()` para os sete algoritmos.
- Garantir que cada estratégia seja sem estado mutável próprio.
- Criar testes para ponteiro Clock, volta circular, sequência de bits R, classes NRU e criação pela Factory.

### Commit 6A — `feat(io): implementa parser de argumentos e traces`

**Responsável:** Jonathan.  
**Pode ocorrer em paralelo com o Commit 6B, depois do contrato de `ReferenciaPagina`.**

- Interpretar `--algo`, `--frames`, `--trace` e `--verbose`.
- Validar algoritmo, quantidade de frames, argumentos ausentes e opções desconhecidas.
- Ler arquivos `.trace` com uma referência por linha.
- Aceitar leitura implícita quando o tipo de acesso não estiver presente.
- Interpretar `R` e `W` e ignorar comentários/linhas vazias.
- Informar arquivo e número da linha em erros de sintaxe.
- Criar testes de parser e traces pequenos para leitura, escrita e entrada inválida.

### Commit 6B — `feat(simulacao): implementa execução passo a passo e histórico`

**Responsável:** Samuel.  
**Pode ocorrer em paralelo com o Commit 6A, após os contratos de estado e resultado.**

- Implementar `Simulacao` sobre o vetor de referências.
- Executar exatamente uma referência por `avancar()`.
- Implementar `HistoricoSimulacao` com snapshots do estado completo.
- Implementar `voltar()`, `reiniciar()` e `executar_tudo()`.
- Preservar o resultado do passo atual para apresentação.
- Garantir restauração de páginas, bits R/M, timestamps, contadores LFU/MFU, ponteiro Clock e estatísticas.
- Criar testes de avanço, retorno, reinício e reprodução determinística após voltar.

### Commit 7 — `feat(cli): implementa pager e modo verbose`

**Responsáveis:** Samuel e Jonathan; integração liderada por Jonathan.

- Criar o executável `pager` com a interface do enunciado.
- Montar `ArgumentosExecucao`, trace, Factory e `Simulacao`.
- Imprimir uma linha por referência quando `--verbose` estiver ativo.
- Mostrar página removida e escrita em disco nas faltas com evicção.
- Imprimir o resumo final com todas as métricas e frames residentes.
- Conferir o formato da saída com o exemplo do PDF.
- Testar erros de argumentos, arquivo inexistente e trace vazio.

### Commit 8A — `feat(app): implementa visualização dos frames`

**Responsável:** Samuel.  
**Pode ocorrer em paralelo com o Commit 8B, usando arquivos/componentes separados.**

- Criar a tela principal e a representação dos frames.
- Exibir índices, páginas residentes e frames vazios.
- Destacar acerto/falta, página carregada, vítima removida e escrita em disco.
- Mostrar frames examinados e dados da escolha da vítima.
- Exibir estatísticas acumuladas.
- Manter os componentes de desenho separados da lógica de simulação.

### Commit 8B — `feat(app): implementa controles da simulação`

**Responsável:** Jonathan.  
**Pode ocorrer em paralelo com o Commit 8A, usando arquivos/componentes separados.**

- Receber algoritmo, frames e caminho do trace ou permitir sua seleção na interface.
- Implementar Avançar, Voltar, Executar tudo e Reiniciar.
- Exibir referência atual, tipo de acesso e progresso.
- Conectar os controles exclusivamente à classe `Simulacao`.
- Garantir que a TUI funcione com os sete algoritmos e quantidades variáveis de frames.
- Testar a compilação com `BUILD_TUI=OFF` para garantir que a CLI não dependa de FTXUI.

### Commit 9 — `test: valida algoritmos e resultados dos traces oficiais`

**Responsáveis:** Samuel e Jonathan.

- Executar todos os testes unitários.
- Criar testes de integração dos sete algoritmos com o trace oficial e 3/4 frames.
- Validar os casos de Belady com FIFO, LRU e Ótimo.
- Validar as métricas do trace de escritas para FIFO, LRU, Clock e NRU.
- Conferir que o resumo final da CLI e os dados apresentados pela TUI correspondam ao mesmo resultado.
- Testar voltar e avançar em situações com evicção e escrita em disco.
- Corrigir divergências entre o comportamento implementado e as regras do enunciado.

### Commit 10 — `docs: documenta arquitetura, execução e experimentos`

**Responsáveis:** Samuel e Jonathan.

- Atualizar o README com objetivo, algoritmos, dependências e instruções de compilação.
- Documentar os comandos de execução e o modo verbose.
- Documentar o formato `.trace` e incluir os três arquivos fornecidos no enunciado.
- Criar `docs/arquitetura.md`, descrevendo módulos, fluxo, modelos e padrões usados.
- Criar `docs/analise_experimentos.md` com tabelas dos resultados, anomalia de Belady e efeito da localidade de referência. Se necessário, adicionar traces sintéticos com conjunto de trabalho concentrado e sequência mais dispersa para comparar faltas; identificá-los como experimentos próprios, não como resultados oficiais do enunciado.
- Descrever a TUI como recurso bônus, caso seja implementada.

---

## 10. Casos de teste e critérios de validação

A implementação só deve ser considerada concluída quando os resultados forem compatíveis com o enunciado e os casos adicionais cobrirem os detalhes de cada algoritmo.

### 10.1 Trace oficial — `silberschatz2001.trace`

Validar as faltas de página para todos os algoritmos com 3 e 4 frames:

| Frames | FIFO | LRU | Ótimo | Clock | NRU | LFU | MFU |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 3 | 15 | 12 | 9 | 14 | 10 | 13 | 15 |
| 4 | 10 | 8 | 8 | 9 | 9 | 9 | 12 |

Esses valores são os resultados de referência apresentados no enunciado. Como esse trace contém apenas leituras, as páginas não ficam modificadas e a quantidade de escritas em disco deve ser zero.

### 10.2 Trace de Belady — `belady.trace`

Validar os valores explicitados no enunciado:

| Frames | FIFO | LRU | Ótimo |
|---:|---:|---:|---:|
| 3 | 9 | 10 | 7 |
| 4 | 10 | 8 | 6 |

O FIFO apresenta a anomalia de Belady nesse caso: ao aumentar de 3 para 4 frames, as faltas aumentam de 9 para 10. O documento de análise deve executar os sete algoritmos nos dois tamanhos de memória, identificar experimentalmente quais apresentam a anomalia e explicar o resultado. Não assumir valores para Clock, NRU, LFU ou MFU que não estejam tabelados no enunciado.

### 10.3 Trace de escritas — `escritas.trace`

Com 3 frames, validar as métricas informadas:

| Algoritmo | Faltas | Evicções | Escritas em disco |
|---|---:|---:|---:|
| FIFO | 6 | 3 | 3 |
| LRU | 9 | 6 | 3 |
| Clock | 8 | 5 | 3 |
| NRU | 9 | 6 | 2 |

Não inventar valores esperados para algoritmos que não aparecem nessa tabela. Eles ainda devem ser executados e podem ser analisados experimentalmente.

### 10.4 Testes unitários adicionais

**Estado e processamento**

- [ ] A inicialização cria exatamente N frames vazios.
- [ ] Uma página nova ocupa o menor frame livre.
- [ ] Uma referência a página residente é acerto e não gera falta/evicção.
- [ ] Uma página ausente gera falta.
- [ ] Só ocorre evicção quando todos os frames estão ocupados.
- [ ] Uma vítima com M = 1 gera uma escrita em disco.
- [ ] Uma página com M = 1 que permanece residente ao final não gera escrita.
- [ ] O conjunto residente final preserva os índices dos frames.

**Algoritmos**

- [ ] FIFO remove a página com menor ordem de carregamento.
- [ ] LRU atualiza a última utilização também em acertos.
- [ ] Ótimo consulta apenas referências posteriores à atual.
- [ ] Ótimo prioriza páginas que não serão mais acessadas.
- [ ] Clock começa com ponteiro 0 e não o move ao preencher frames livres.
- [ ] Clock zera R durante a varredura e avança o ponteiro após evicção.
- [ ] NRU classifica páginas com `2 * R + M`.
- [ ] NRU zera apenas R depois de cada 4ª referência.
- [ ] LFU escolhe o menor contador desde o carregamento.
- [ ] MFU escolhe o maior contador desde o carregamento.
- [ ] LFU/MFU reiniciam a contagem quando a página sai e volta.
- [ ] Empates seguem o critério de residência mais antiga definido no enunciado.

**Parser e interfaces**

- [ ] `--frames` rejeita zero, negativos e valores não numéricos.
- [ ] `--algo` rejeita identificadores não suportados.
- [ ] `--trace` é obrigatório e o arquivo é validado antes da simulação.
- [ ] Linhas em branco e comentários são ignorados.
- [ ] Página sem tipo de acesso é interpretada como leitura.
- [ ] Tipos diferentes de R/W e campos extras geram erro com número da linha.
- [ ] A CLI funciona sem a TUI.
- [ ] `--verbose` mostra o estado dos frames depois de cada referência.

**Histórico e visualização**

- [ ] Cada referência representa um passo.
- [ ] Voltar restaura o estado completo, incluindo metadados do algoritmo.
- [ ] Avançar novamente após voltar reproduz o mesmo resultado.
- [ ] Reiniciar retorna a todos os frames vazios e zera as métricas.
- [ ] A visualização distingue acerto, falta, carregamento, evicção e escrita em disco.
- [ ] A TUI funciona com qualquer algoritmo, trace válido e número de frames.

---

## 11. Estratégia de trabalho em dupla

1. **Definir contratos antes de dividir tarefas.** Os headers do Commit 3 devem ser revisados por ambos.
2. **Usar branches por responsabilidade**, por exemplo `feat/core-pager`, `feat/algoritmos-fifo-lru`, `feat/algoritmos-clock-nru`, `feat/io-trace`, `feat/simulacao-historico` e `feat/app-visualizacao`.
3. **Evitar editar o mesmo `.cpp` em paralelo.** As tarefas paralelas devem atuar em arquivos separados e integrar pelos headers comuns.
4. **Manter as estratégias sem estado mutável.** Isso reduz conflitos e simplifica testes e histórico.
5. **Integrar frequentemente.** Cada branch deve compilar e executar os testes do módulo antes do merge.
6. **Não duplicar regras.** A atualização de bits, métricas e frames ocorre no `core`; as estratégias apenas escolhem a vítima.
7. **Fazer revisão cruzada.** Quem implementar um algoritmo revisa os testes do processamento; quem implementar o núcleo revisa o comportamento das estratégias.
8. **Separar a visualização da simulação.** A TUI só consome estado e resultados já calculados.

### Visão resumida das responsabilidades

| Etapa | Samuel | Jonathan | Paralelismo |
|---|---|---|---|
| Fundação | Estrutura CMake e contratos do core | Revisão de contratos e estrutura de algoritmos/io | Em conjunto |
| Núcleo | Modelos, `GerenciadorMemoria` e métricas | Revisão do fluxo e testes de integração inicial | Após o contrato, revisão cruzada |
| Algoritmos | Ótimo, LFU e MFU | FIFO, LRU, Clock, NRU e Factory | Sim, após o Commit 3 |
| Entrada | Apoio aos testes dos traces | Argumentos CLI e parser `.trace` | Sim, após os modelos |
| Simulação | Histórico Memento, avanço, retorno e reinício | Integração da Factory e revisão do executor | Sim, após os contratos |
| CLI | Revisão do formato de saída | `pager`, resumo e modo verbose | Integração conjunta |
| TUI | Visualização dos frames, destaques e estatísticas | Controles, configuração e progresso | Sim, em componentes separados |
| Finalização | Testes de core, histórico e visualização | Testes de algoritmos, parser e CLI | Em conjunto |
| Documentação | Arquitetura e plano | README e análise dos experimentos | Em conjunto |

A divisão é uma proposta inicial. Se algum algoritmo ou módulo exigir mais trabalho do que o previsto, redistribuir as tarefas antes de iniciar a etapa seguinte.

---

## 12. Critério de conclusão

O trabalho estará pronto quando:

- os sete algoritmos estiverem implementados conforme as regras do enunciado;
- o programa aceitar qualquer arquivo `.trace` válido e qualquer quantidade de frames maior ou igual a 1;
- as métricas e os conjuntos residentes finais estiverem corretos;
- os resultados de referência do enunciado forem reproduzidos nos cenários tabelados;
- o modo verbose apresentar uma linha por referência e explicar evicções;
- a análise experimental abordar a anomalia de Belady e a localidade de referência;
- a TUI bônus, caso incluída, permitir visualizar e controlar os passos sem duplicar a lógica do core;
- a CLI compilar sem FTXUI;
- README e documentação explicarem compilação, execução, formato dos traces, arquitetura e decisões de implementação.
