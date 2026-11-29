# SO-Trabalho-03-Paginacao

Simulador de substituição de páginas para a disciplina de Sistemas Operacionais. O programa lê uma sequência de acessos à memória e calcula faltas de página, taxa de faltas, evicções, escritas em disco e as páginas residentes ao final. A CLI é a interface principal. A interface de terminal interativa é um bônus.

| Identificador | Algoritmo |
| --- | --- |
| `fifo` | FIFO, remove a página carregada há mais tempo |
| `lru` | LRU, remove a página usada há mais tempo |
| `opt` | Ótimo, remove a página cujo próximo uso está mais distante ou que não voltará a ser usada |
| `clock` | Segunda Chance/Clock, faz uma varredura circular usando o bit R |
| `nru` | NRU, escolhe pela menor classe definida pelos bits R e M |
| `lfu` | LFU, remove a página com menos acessos desde a carga |
| `mfu` | MFU, remove a página com mais acessos desde a carga |

## Compilar e executar a CLI

Requisitos: CMake 3.20 ou mais recente, compilador e biblioteca padrão com suporte a C++23 e uma ferramenta de build compatível com o gerador do CMake, como GNU Make. Os comandos abaixo usam os caminhos gerados em Linux. Foram verificados com GCC 14.2 e CMake 3.31.10.

Execute na raiz do repositório. Com `BUILD_TUI=OFF`, o CMake compila a CLI sem procurar ou baixar FTXUI.

```sh
cmake -S . -B build -DBUILD_TUI=OFF
cmake --build build
./build/cli/pager --algo lru --frames 3 --trace traces/silberschatz2001.trace
./build/cli/pager --algo lru --frames 3 --trace traces/silberschatz2001.trace --verbose
```

| Argumento | Descrição |
| --- | --- |
| `--algo` | Identificador obrigatório da tabela acima. |
| `--frames` | Quantidade obrigatória de quadros, um inteiro maior ou igual a 1. |
| `--trace` | Caminho obrigatório para o arquivo de referências. |
| `--verbose` | Opção da CLI que exibe uma linha por acesso, com passo, referência, quadros após o acesso e acerto ou falta. Indica a vítima e a escrita em disco quando ocorrem. |

O resumo lista as métricas e o conjunto residente por índice de quadro. Um ponto (`.`) indica um quadro vazio no verbose e no resumo.

Para um nome de arquivo que começa com `--`, use `--trace=--amostra.trace` ou `--trace ./--amostra.trace`. As duas formas também funcionam na TUI.

## Formato do trace

Cada linha de dados contém um número de página inteiro não negativo e, opcionalmente, `R` para leitura ou `W` para escrita. As letras são maiúsculas. Quando o tipo é omitido, o acesso é leitura. Linhas em branco e comentários iniciados por `#` são ignorados.

```text
# Exemplo
7
0 R
1 W
```

Os três arquivos oficiais do enunciado estão em [traces/](traces/): [Silberschatz](traces/silberschatz2001.trace), [Belady](traces/belady.trace) e [acessos de escrita](traces/escritas.trace). O programa também aceita outros arquivos no mesmo formato.

## Bônus: interface de terminal

Com `BUILD_TUI=ON`, o CMake procura uma instalação compatível com FTXUI 6. Se precisar baixar o código da versão `v6.1.9`, o build requer Git e acesso ao GitHub.

```sh
cmake -S . -B build-tui -DBUILD_TUI=ON
cmake --build build-tui --target pager_tui
./build-tui/app/pager_tui --algo lru --frames 3 --trace traces/silberschatz2001.trace
```

A tela mostra a referência atual, os quadros, os detalhes da substituição e as métricas. Use os botões ou os atalhos `a` para avançar, `v` para voltar, `t` para executar tudo e `r` para reiniciar. Use `PgUp` e `PgDn` para rolar a tela e `q` para sair.

## Documentação

- [Arquitetura e decisões de implementação](docs/arquitetura.md)
- [Resultados e reprodução dos experimentos](docs/analise_experimentos.md)
- [Plano de implementação](docs/PLANO_IMPLEMENTACAO.md)
