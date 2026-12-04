#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
printf 'imagem,modalidade,k,componentes,tempo_ms\n' > 'Letra A/images/saida/resultados.csv'
for imagem in objetos paisagem textura; do
    for modo in color grayscale; do
        for k in 100 300 500; do
            saida="Letra A/images/saida/$modo/${imagem}_k${k}.png"
            relatorio=$(./build/letraA "Letra A/images/original/$imagem.jpg" "$modo" "$k" "$saida")
            componentes=$(printf '%s\n' "$relatorio" | awk '/^Componentes:/ {print $2}')
            tempo=$(printf '%s\n' "$relatorio" | awk '/^Tempo / {print $(NF-1)}')
            printf '%s,%s,%s,%s,%s\n' "$imagem" "$modo" "$k" "$componentes" "$tempo" >> 'Letra A/images/saida/resultados.csv'
            printf '%s %s k=%s: %s componentes, %s ms\n' "$imagem" "$modo" "$k" "$componentes" "$tempo"
        done
    done
done
