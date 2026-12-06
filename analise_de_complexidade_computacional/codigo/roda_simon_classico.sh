#!/usr/bin/env bash
# ============================================================
#  Roda o simon_classico no PIOR CASO para n = 2 ... 21 e desenha,
#  com o YouPlot (comando uplot), um gráfico de barras em escala
#  LINEAR do número de consultas por n -- para mostrar o crescimento
#  exponencial.
#
#  Pior caso da busca sequencial: s = 100...0 (bit mais alto de s
#  ligado). A primeira colisão só aparece em x = 2^(n-1), o que
#  exige 2^(n-1)+1 consultas ao oráculo.
#
#  Uso:  ./roda_simon_classico.sh [n_min] [n_max]
#    n_min, n_max = faixa de n (padrão: 2 e 21)
#
#  Requer o YouPlot: https://github.com/red-data-tools/YouPlot
#    gem install youplot      (no Ubuntu/WSL: antes, sudo apt install ruby-dev)
#    brew install youplot     (macOS / Homebrew)
#  Para usar um executável fora do PATH: UPLOT=/caminho/uplot ./roda_simon_classico.sh
# ============================================================
set -euo pipefail

DIR="$(cd "$(dirname "$0")" && pwd)"
BIN="$DIR/simon_classico"
N_MIN="${1:-2}"
N_MAX="${2:-21}"
UPLOT="${UPLOT:-uplot}"

if ! [[ "$N_MIN" =~ ^[0-9]+$ && "$N_MAX" =~ ^[0-9]+$ ]] || ((N_MIN < 2 || N_MIN > N_MAX)); then
    echo "uso: $0 [n_min] [n_max]   (com 2 <= n_min <= n_max)" >&2
    exit 1
fi

if ! command -v "$UPLOT" > /dev/null; then
    echo "YouPlot (uplot) não encontrado. Instale com:" >&2
    echo "  gem install youplot     (no Ubuntu/WSL: antes, sudo apt install ruby-dev)" >&2
    echo "  brew install youplot    (macOS / Homebrew)" >&2
    exit 1
fi

# Compila se o executável não existe ou está desatualizado
if [[ ! -x "$BIN" || "$DIR/simon_classico.c" -nt "$BIN" ]]; then
    echo "Compilando simon_classico.c ..."
    gcc -Wall -Wextra -O2 -o "$BIN" "$DIR/simon_classico.c"
fi

# Chave do pior caso: s = 1 seguido de n-1 zeros
chave_pior_caso() {
    local n=$1
    echo "1$(printf '%*s' $((n - 1)) '' | tr ' ' '0')"
}

# Executa o programa para cada n e guarda "n=<n><TAB><consultas>"
DADOS=""
for ((n = N_MIN; n <= N_MAX; n++)); do
    s=$(chave_pior_caso "$n")
    saida=$("$BIN" "$n" "$s")
    consultas=$(sed -n 's/.*(\([0-9]*\) consultas).*/\1/p' <<< "$saida")
    encontrado=$(sed -n 's/s encontrado = \([01]*\).*/\1/p' <<< "$saida")
    if [[ "$encontrado" != "$s" || "$consultas" -ne $(( (1 << (n - 1)) + 1 )) ]]; then
        echo "ERRO: n=$n, s=$s, encontrado=$encontrado, consultas=$consultas" >&2
        exit 1
    fi
    DADOS+="n=$n"$'\t'"$consultas"$'\n'
done

# Gráfico de barras em escala linear (o YouPlot escreve o gráfico na
# saída de erro por padrão; -o manda para a saída padrão)
printf '%s' "$DADOS" | "$UPLOT" bar -d $'\t' -o -w 120 \
    -t "Simon clássico -- pior caso: consultas = 2^(n-1)+1" \
    --xlabel "consultas ao oráculo (escala linear)"
