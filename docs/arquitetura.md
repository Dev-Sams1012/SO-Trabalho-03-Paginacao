# Arquitetura do simulador

## Módulos e dependências

Uma seta aponta do consumidor para o módulo do qual ele depende.

```mermaid
flowchart LR
    algoritmos --> core
    io --> core
    simulacao --> core
    simulacao --> algoritmos
    cli --> io
    cli --> simulacao
    app --> io
    app --> simulacao
    app --> FTXUI
```

| Módulo | Responsabilidade |
| --- | --- |
| `core` | Define a representação dos quadros, o estado, os resultados e o contrato das estratégias. O `GerenciadorMemoria` aplica as alterações e mantém as métricas. |
| `algoritmos` | Implementa as sete estratégias de substituição e sua Factory. |
| `io` | Valida argumentos e converte linhas do arquivo em referências tipadas usando os modelos de `core`. |
| `simulacao` | Percorre o trace, oferece operações de navegação e preserva os estados anteriores. |
| `cli` | Monta a execução, imprime o verbose e apresenta o resumo em texto. |
| `app` | Com `BUILD_TUI=ON`, renderiza o estado e liga os controles às operações de `Simulacao`. |

Os módulos `core`, `algoritmos`, `io` e `simulacao` são bibliotecas estáticas. Em `app`, o alvo `visualizacao` desenha a tela, e `pager_tui` configura a entrada e conecta os controles. O acesso a FTXUI ocorre no módulo opcional.

## Modelos e estado restaurável

Uma `ReferenciaPagina` contém a página, em `std::size_t`, e o `TipoAcesso`. A representação interna é compartilhada pela CLI e pela TUI. O vetor de `Quadro` usa a posição de cada elemento como índice do quadro físico.

| Campo de `Quadro` | Atualização e uso |
| --- | --- |
| `pagina` | `std::optional<std::size_t>`. A ausência de valor indica um quadro livre. A página 0 é válida. |
| `bit_referencia` (R) | Ativado em todo acesso. Clock e NRU podem solicitar seu reset. |
| `bit_modificacao` (M) | Ativado em acessos de escrita e mantido durante a residência. Uma evicção com M ativo conta como escrita em disco. |
| `ordem_carregamento` | Começa em 1 e avança a cada carga. FIFO usa essa ordem, que também serve para desempatar estratégias com candidatos equivalentes. |
| `ultimo_acesso` | Passo lógico a partir de 1, atualizado também em acertos e usado por LRU. |
| `acessos_desde_carga` | Começa em 1 na carga e aumenta nos acertos. LFU e MFU consultam esse valor. |

`EstadoMemoria` reúne os quadros, as estatísticas acumuladas, o número de referências processadas, a próxima ordem de carregamento e a posição do ponteiro Clock. A posição corrente no trace é derivada da quantidade de referências processadas. O ponteiro inicia no quadro 0.

`ResultadoPasso` registra referência, passo, acerto ou falta, índice do quadro, páginas carregada e removida quando aplicável, escrita em disco e os ajustes da estratégia. `ResultadoExecucao` agrupa as estatísticas e as páginas residentes na ordem dos quadros.

## Strategy e fluxo de uma referência

`IEstrategiaSubstituicao` define os métodos `const` `escolher_vitima` e `finalizar_referencia`. O `ContextoSubstituicao` fornece o estado por referência constante, o trace completo por `std::span<const ReferenciaPagina>` e o índice corrente a partir de 0. As estratégias concretas são sem estado interno mutável.

1. O gerenciador contabiliza a referência e procura a página nos quadros. Em um acerto, atualiza os metadados do acesso.
2. Em uma falta, contabiliza a falta e procura o quadro livre de menor índice. Com todos os quadros ocupados, chama `escolher_vitima`. A decisão pode informar os quadros examinados, bits R a zerar, novo ponteiro Clock, classe NRU ou frequência da vítima.
3. O gerenciador aplica os ajustes da escolha, contabiliza a evicção e eventual escrita em disco e carrega a página. Após atualizar o quadro, chama `finalizar_referencia` inclusive nos acertos. O hook padrão retorna ajustes vazios. O NRU solicita o reset de R após cada quarta referência, mantendo M.
4. O gerenciador aplica os ajustes posteriores e devolve o `ResultadoPasso`. A taxa de faltas é calculada a partir dos contadores, com valor zero antes do primeiro acesso.

## Factory e Memento

A CLI e a TUI fornecem `FabricaAlgoritmos::criar` como função de criação ao construir `Simulacao`. A Factory converte `AlgoritmoSubstituicao` em um `std::unique_ptr<IEstrategiaSubstituicao>`. A simulação transfere a posse da estratégia ao gerenciador.

Em cada avanço, `HistoricoSimulacao` guarda um snapshot completo anterior ao passo e associa a ele o resultado daquele passo. Voltar retira o último registro e restaura seu snapshot. O resultado exibido passa a ser o do passo agora no topo do histórico. Como todos os metadados relevantes são restaurados, avançar novamente reproduz a decisão. Reiniciar restaura o estado inicial e limpa o histórico. Executar tudo avança até o fim do trace e retorna o resumo. O custo de armazenar os snapshots cresce com o produto do número de passos pelo número de quadros.

A referência tipada já é a unidade de execução, e o Memento cobre o retorno de passos. Por isso o projeto dispensa uma hierarquia clássica de Command. A TUI consulta a simulação durante a renderização após eventos dos controles. Esse fluxo é suficiente para a interface atual e dispensa a introdução de Observer.
