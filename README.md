# Simulador de Substituição de Páginas

Trabalho 03 de Sistemas Operacionais: um simulador de paginação que processa
referências a páginas usando diferentes algoritmos de substituição. O projeto
tem duas interfaces:

- **CLI** (`pager`): executa a simulação e mostra as métricas no terminal;
- **TUI** (`pager_tui`): acompanha a simulação passo a passo em uma interface de
  terminal feita com [FTXUI](https://github.com/ArthurSonzogni/FTXUI).

**Equipe:**
- Jonathan Duarte Uchoa
- Samuel Augusto de Abreu

## Funcionalidades

- Algoritmos **FIFO**, **LRU**, **Ótimo**, **Clock/Segunda Chance**, **NRU**,
  **LFU** e **MFU**.
- Referências de leitura e escrita; escritas em páginas removidas são
  contabilizadas como escritas em disco.
- Métricas de faltas de página, taxa de faltas, evicções e escritas em disco,
  além do conjunto residente final.
- Modo detalhado na CLI, com o estado dos quadros e o resultado de cada
  referência.
- Na TUI:
  - visualização da referência atual, dos quadros e dos detalhes da
    substituição;
  - navegação para avançar, voltar, executar toda a simulação e reiniciar;
  - métricas atualizadas durante a simulação.

## Dependências

- Compilador e biblioteca padrão com suporte a **C++23**.
- **CMake 3.20+**.
- **FTXUI 6**. Se não houver uma instalação compatível, o CMake baixa a versão
  `v6.1.9` durante a configuração; nesse caso, é necessário ter `git` e acesso
  ao GitHub.

## Compilação

Execute os comandos na raiz do repositório. A configuração padrão compila a CLI
e a TUI na mesma pasta `build`.

> Na primeira configuração, o CMake pode baixar o FTXUI com `FetchContent`.
> Esse processo requer acesso ao GitHub e pode levar alguns minutos.

```bash
cmake -S . -B build
cmake --build build
```

Os executáveis ficam em:

| Interface | Caminho |
|---|---|
| CLI | `build/cli/pager` |
| TUI | `build/app/pager_tui` |

## Executando a CLI

Informe o algoritmo, a quantidade de quadros e o arquivo de trace:

```bash
./build/cli/pager --algo lru --frames 3 --trace traces/silberschatz2001.trace
```

Para mostrar também o resultado de cada acesso, use `--verbose`:

```bash
./build/cli/pager --algo lru --frames 3 --trace traces/silberschatz2001.trace --verbose
```

| Opção | Descrição |
|---|---|
| `--algo` | Algoritmo: `fifo`, `lru`, `opt`, `clock`, `nru`, `lfu` ou `mfu`. |
| `--frames` | Quantidade de quadros, um inteiro maior ou igual a 1. |
| `--trace` | Caminho para o arquivo de referências. |
| `--verbose` | Exibe uma linha por referência, incluindo os quadros após o acesso, acerto ou falta, eventual página removida e se houve escrita em disco. |

No resumo, um ponto (`.`) indica um quadro vazio.

## Executando a TUI

```bash
./build/app/pager_tui --algo lru --frames 3 --trace traces/silberschatz2001.trace
```

| Controle | O que faz |
|---|---|
| Avançar (`a`) | Processa a próxima referência. |
| Voltar (`v`) | Retorna ao estado do passo anterior. |
| Executar tudo (`t`) | Processa o trace até o fim. |
| Reiniciar (`r`) | Retorna ao estado inicial. |
| `PgUp` / `PgDn` | Rola a tela. |
| `q` | Sai da interface. |

## Formato dos traces

Cada linha de dados contém um número de página inteiro não negativo e,
opcionalmente, `R` para leitura ou `W` para escrita, em letras maiúsculas. Quando o tipo é omitido, o
acesso é de leitura. Linhas em branco e comentários iniciados por `#` são
ignorados.

```text
# Exemplo
7
0 R
1 W
```

Os traces incluídos estão em [`traces/`](traces/):

| Arquivo | Descrição |
|---|---|
| [`silberschatz2001.trace`](traces/silberschatz2001.trace) | Sequência de referências de Silberschatz. |
| [`belady.trace`](traces/belady.trace) | Sequência de referências de Belady. |
| [`escritas.trace`](traces/escritas.trace) | Exemplo com acessos de escrita. |

## Organização do código

```text
core/        estado da memória, modelos, resultados e métricas
algoritmos/  estratégias de substituição e fábrica de algoritmos
io/          argumentos da execução e leitura de traces
simulacao/   execução passo a passo e histórico da simulação
cli/         interface de linha de comando
app/         interface de terminal com FTXUI
traces/      traces de exemplo
docs/        documentação do projeto
```

Mais detalhes sobre a arquitetura e as decisões de implementação estão em
[`docs/arquitetura.md`](docs/arquitetura.md). Os resultados dos experimentos
estão em [`docs/analise_experimentos.md`](docs/analise_experimentos.md).
