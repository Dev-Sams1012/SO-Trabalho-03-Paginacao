# Análise experimental

Reprodução (na raiz do repositório):

```sh
# Compilação
cmake -S . -B build
cmake --build build

# Silberschatz e Belady, com 3 e 4 frames
for trace in silberschatz2001 belady; do
    for frames in 3 4; do
        echo "==================== $trace.trace | $frames frames ===================="
        for algo in fifo lru opt clock nru lfu mfu; do
            ./build/cli/pager --algo "$algo" --frames "$frames" --trace "traces/$trace.trace"
            echo "----------------------------------------"
        done
        echo
    done
done

# Acessos de escrita, com 3 frames
echo "==================== escritas.trace | 3 frames ===================="
for algo in fifo lru opt clock nru lfu mfu; do
    ./build/cli/pager --algo "$algo" --frames 3 --trace traces/escritas.trace
    echo "----------------------------------------"
done
```

Todas as contagens que aparecem no enunciado conferem. Os traços oficiais só têm
leituras, então não há escritas em disco neles.

## Faltas de página (evicções = faltas − frames)

| Algoritmo | Silberschatz (3) | Silberschatz (4) | Belady (3) | Belady (4) |
|---|---:|---:|---:|---:|
| FIFO | 15 | 10 | 9 | **10** |
| LRU | 12 | 8 | 10 | 8 |
| Ótimo | 9 | 8 | 7 | 6 |
| Clock | 14 | 9 | 9 | **10** |
| NRU | 10 | 9 | 10 | 6 |
| LFU | 13 | 9 | 10 | 8 |
| MFU | 15 | 12 | 9 | **10** |

## Anomalia de Belady

Com `belady.trace`, **FIFO, Clock e MFU** apresentam a anomalia: as faltas sobem
de 9 para 10 ao passar de 3 para 4 frames.

Por quê: LRU e Ótimo são *algoritmos de pilha*. A prioridade de cada página
(último acesso ou próximo acesso) depende só da cadeia de referências, não do
número de frames. Por isso, o conjunto residente com N frames está sempre contido
no conjunto com N+1, e um frame a mais nunca causa mais faltas. FIFO não tem
essa propriedade: a vítima depende da ordem de carga, que muda com o número de
frames. Com 4 frames, as páginas 1 e 2 são removidas justamente antes de serem
reacessadas. O Clock, com todos os bits R iguais a 1, degenera em FIFO. O MFU,
com contadores empatados, cai no desempate por carga mais antiga, ou seja, também
em FIFO. NRU e LFU não mostraram a anomalia neste traço, mas também não são
algoritmos de pilha, então não há garantia de que nunca a apresentem.

## Acessos de escrita (`escritas.trace`, 3 frames)

| Algoritmo | Faltas | Evicções | Escritas em disco |
|---|---:|---:|---:|
| FIFO | 6 | 3 | 3 |
| LRU | 9 | 6 | 3 |
| Ótimo | 6 | 3 | 3 |
| Clock | 8 | 5 | 3 |
| NRU | 9 | 6 | 2 |
| LFU | 8 | 5 | 2 |
| MFU | 6 | 3 | 3 |

O NRU prioriza vítimas com M = 0 e por isso teve menos escritas que o FIFO
(2 contra 3), embora com mais faltas (9 contra 6).

## Localidade de referência (24 referências, 3 frames)

Os dois traços acessam as páginas 0 a 5 quatro vezes cada. No **concentrado**,
as quatro passagens por `0 1 2` vêm antes das quatro por `3 4 5`. No
**disperso**, a sequência `0 1 2 3 4 5` se repete quatro vezes.

| Algoritmo | Concentrado | Disperso |
|---|---:|---:|
| FIFO, LRU, Clock, NRU, MFU | 6 | 24 |
| Ótimo | 6 | 16 |
| LFU | 15 | 24 |

Com boa localidade, o conjunto de trabalho cabe nos frames e só ocorrem as faltas
iniciais. Sem localidade, quase toda referência é falta. O LFU é a exceção no
concentrado: os contadores altos acumulados na primeira fase prendem as páginas
antigas e atrasam a entrada das novas.