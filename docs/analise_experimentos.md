# Análise experimental

## Como reproduzir

As medições foram feitas com a CLI compilada com GCC 14.2 e CMake 3.31.10. A partir da raiz do repositório, execute:

```sh
cmake -S . -B build -DBUILD_TUI=OFF
cmake --build build

for trace in silberschatz2001 belady; do
    for frames in 3 4; do
        for algo in fifo lru opt clock nru lfu mfu; do
            ./build/cli/pager --algo "$algo" --frames "$frames" --trace "traces/$trace.trace"
        done
    done
done

for algo in fifo lru opt clock nru lfu mfu; do
    ./build/cli/pager --algo "$algo" --frames 3 --trace traces/escritas.trace
done
```

## Silberschatz

O trace contém 20 referências de leitura. As 14 contagens de faltas coincidiram com a seção 10.1 do plano. Todas as escritas em disco foram zero.

| Algoritmo | Faltas (3) | Evicções (3) | Escritas (3) | Faltas (4) | Evicções (4) | Escritas (4) |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| FIFO | 15 | 12 | 0 | 10 | 6 | 0 |
| LRU | 12 | 9 | 0 | 8 | 4 | 0 |
| Ótimo | 9 | 6 | 0 | 8 | 4 | 0 |
| Clock | 14 | 11 | 0 | 9 | 5 | 0 |
| NRU | 10 | 7 | 0 | 9 | 5 | 0 |
| LFU | 13 | 10 | 0 | 9 | 5 | 0 |
| MFU | 15 | 12 | 0 | 12 | 8 | 0 |

Com quatro quadros, todos os algoritmos tiveram menos faltas para essa sequência. Ótimo teve o menor número com três quadros (9), e empatou com LRU com quatro (8).

## Belady

O trace contém 12 referências de leitura. As contagens de FIFO, LRU e Ótimo coincidiram com a seção 10.2. Clock, NRU, LFU e MFU são medições desta execução.

| Algoritmo | Faltas (3) | Evicções (3) | Escritas (3) | Faltas (4) | Evicções (4) | Escritas (4) |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| FIFO | 9 | 6 | 0 | 10 | 6 | 0 |
| LRU | 10 | 7 | 0 | 8 | 4 | 0 |
| Ótimo | 7 | 4 | 0 | 6 | 2 | 0 |
| Clock | 9 | 6 | 0 | 10 | 6 | 0 |
| NRU | 10 | 7 | 0 | 6 | 2 | 0 |
| LFU | 10 | 7 | 0 | 8 | 4 | 0 |
| MFU | 9 | 6 | 0 | 10 | 6 | 0 |

FIFO, Clock e MFU apresentaram a anomalia de Belady neste trace. Cada um passou de 9 faltas com três quadros para 10 com quatro, elevando a taxa de 75,00% para 83,33%. Nos três casos, as execuções mostraram a mesma sequência de vítimas para uma dada capacidade. Com três quadros, as páginas 1 e 2 já haviam sido recarregadas quando a página 5 chegou no passo 7. Elas ficaram residentes e deram acertos nos passos 8 e 9. Com quatro quadros, a chegada de 5 removeu a página 1. A referência seguinte a 1 removeu a página 2, e os passos 7 a 12 foram todos faltas.

O FIFO segue a ordem de carregamento. Nesta sequência, o Clock seguiu as mesmas vítimas porque a primeira varredura zerou todos os bits R e, nas trocas seguintes, a ordem circular produziu as mesmas escolhas. No MFU com quatro quadros, os acertos prévios nas páginas 1 e 2 aumentaram suas frequências. A página 1 foi a primeira vítima entre elas pelo desempate de residência, e a página 2 foi a próxima. Assim, aumentar a capacidade mudou a ordem das substituições. A memória com quatro quadros nem sempre continha todas as páginas da memória com três.

LRU e Ótimo tiveram menos faltas com quatro quadros, assim como NRU e LFU nesta sequência. Para conferir as decisões passo a passo:

```sh
for algo in fifo clock mfu; do
    for frames in 3 4; do
        ./build/cli/pager --algo "$algo" --frames "$frames" --trace traces/belady.trace --verbose
    done
done
```

## Acessos de escrita

O trace contém dez referências e foi executado com três quadros. As métricas de FIFO, LRU, Clock e NRU coincidiram com a seção 10.3. Os outros resultados são experimentais.

| Algoritmo | Faltas | Evicções | Escritas em disco |
| --- | ---: | ---: | ---: |
| FIFO | 6 | 3 | 3 |
| LRU | 9 | 6 | 3 |
| Ótimo | 6 | 3 | 3 |
| Clock | 8 | 5 | 3 |
| NRU | 9 | 6 | 2 |
| LFU | 8 | 5 | 2 |
| MFU | 6 | 3 | 3 |

Uma escrita em disco ocorre quando a vítima está modificada. NRU teve nove faltas e duas escritas, enquanto FIFO teve seis faltas e três escritas. Neste caso, as duas métricas favoreceram estratégias diferentes.

## Localidade de referência

Este experimento próprio usa dois traces sintéticos de leitura, separados dos arquivos oficiais. Ambos têm 24 acessos às mesmas seis páginas, com cada página aparecendo quatro vezes. O trace concentrado percorre quatro vezes as páginas 0–2 e depois quatro vezes as páginas 3–5. O disperso percorre quatro vezes as seis páginas em sequência. Ambos usam três quadros, portanto cada fase do concentrado cabe inteira na memória, enquanto um ciclo do disperso usa o dobro da capacidade.

Crie e execute as duas entradas temporárias na raiz do repositório:

```sh
experimento=$(mktemp -d)
for grupo in '0 1 2' '3 4 5'; do
    for repeticao in 1 2 3 4; do
        for pagina in $grupo; do printf '%s\n' "$pagina"; done
    done
done > "$experimento/concentrada.trace"
for repeticao in 1 2 3 4; do
    printf '%s\n' 0 1 2 3 4 5
done > "$experimento/dispersa.trace"

for trace in concentrada dispersa; do
    for algo in fifo lru opt clock nru lfu mfu; do
        ./build/cli/pager --algo "$algo" --frames 3 --trace "$experimento/$trace.trace"
    done
done
rm -r "$experimento"
```

| Algoritmo | Faltas concentrada | Evicções concentrada | Faltas dispersa | Evicções dispersa |
| --- | ---: | ---: | ---: | ---: |
| FIFO | 6 | 3 | 24 | 21 |
| LRU | 6 | 3 | 24 | 21 |
| Ótimo | 6 | 3 | 16 | 13 |
| Clock | 6 | 3 | 24 | 21 |
| NRU | 6 | 3 | 24 | 21 |
| LFU | 15 | 12 | 24 | 21 |
| MFU | 6 | 3 | 24 | 21 |

Os sete algoritmos tiveram menos faltas no trace concentrado. Para seis deles, bastaram três cargas por fase, totalizando seis faltas em 24 referências. LFU teve 15 faltas porque, na transição, páginas da primeira fase ainda tinham contadores altos. As páginas novas entravam com contador 1 e eram removidas antes de acumular frequência, até o fim dessa sequência. No trace disperso, Ótimo aproveitou o conhecimento dos acessos futuros e obteve 16 faltas. Os demais tiveram 24. Ambos os traces registraram zero escritas em disco para todos os algoritmos. Como a frequência por página é idêntica, a diferença medida decorre da ordem e da proximidade dos reusos.
