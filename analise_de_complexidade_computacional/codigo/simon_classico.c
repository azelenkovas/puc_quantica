#include <stdio.h>
#include <stdlib.h>

static unsigned segredo;   /* s: escondido dentro do oraculo   */
static long consultas = 0; /* quantas vezes f foi chamada      */

/* Oraculo (caixa-preta): f(x) = f(x XOR s). */
unsigned f(unsigned x) {
    consultas++;
    unsigned b = segredo & (~segredo + 1); /* bit 1 mais baixo de s */
    return (x & b) ? (x ^ segredo) : x;
}

/* Busca deterministica por colisao f(x) == f(x') */
unsigned simon_classico(int n) {
    unsigned N = 1u << n;
    int *visto = malloc(N * sizeof(int)); /* visto[f(x)] = x */
    for (unsigned i = 0; i < N; i++) visto[i] = -1;

    unsigned s = 0;                        /* sem colisao: s = 0 */
    for (unsigned x = 0; x <= N / 2; x++) {/* ate 2^(n-1)+1 consultas */
        unsigned y = f(x);
        if (visto[y] >= 0) {               /* colisao encontrada! */
            s = x ^ (unsigned)visto[y];
            break;
        }
        visto[y] = (int)x;
    }
    free(visto);
    return s;
}

int main(int argc, char *argv[]) {
    int n = (argc > 1) ? atoi(argv[1]) : 3;
    segredo = (argc > 2) ? (unsigned)strtoul(argv[2], NULL, 2) : 6u;
    unsigned s = simon_classico(n);
    printf("s encontrado = ");
    for (int i = n - 1; i >= 0; i--) putchar(((s >> i) & 1) ? '1' : '0');
    printf("  (%ld consultas)\n", consultas);
    return 0;
}
