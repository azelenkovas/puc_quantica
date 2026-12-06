#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <errno.h>

static unsigned long segredo; /* s: escondido dentro do oraculo */
static long consultas = 0;    /* quantas vezes f foi chamada    */

/* Oraculo (caixa-preta): f(x) = f(x XOR s). Aqui m = n. */
unsigned long f(unsigned long x) {
    consultas++;
    unsigned long b = segredo & (~segredo + 1); /* bit 1 mais baixo de s */
    return (x & b) ? (x ^ segredo) : x;
}

/* Maior n aceito: 2^n deve caber em unsigned long e a tabela
   de 2^n posicoes do tipo long deve caber em size_t (malloc). */
int n_maximo(void) {
    int n = (int)(sizeof(unsigned long) * CHAR_BIT) - 1;
    while (n > 0 && (1UL << n) > SIZE_MAX / sizeof(long))
        n--;
    return n;
}

/* Busca deterministica por colisao f(x) == f(x') */
long simon_classico(int n, unsigned long *s) {
    unsigned long N = 1UL << n;               /* seguro: n <= n_maximo() */
    long *visto = malloc(N * sizeof(long));   /* visto[f(x)] = x         */
    if (visto == NULL) return -1;             /* memoria insuficiente    */
    for (unsigned long i = 0; i < N; i++) visto[i] = -1;

    *s = 0;                                   /* sem colisao: s = 0      */
    for (unsigned long x = 0; x <= N / 2; x++) { /* ate 2^(n-1)+1 consultas */
        unsigned long y = f(x);
        if (visto[y] >= 0) {                  /* colisao encontrada!     */
            *s = x ^ (unsigned long)visto[y];
            break;
        }
        visto[y] = (long)x;
    }
    free(visto);
    return 0;
}

int main(int argc, char *argv[]) {
    int n = (argc > 1) ? atoi(argv[1]) : 3;
    if (n < 1 || n > n_maximo()) {
        fprintf(stderr, "n deve estar entre 1 e %d\n", n_maximo());
        return 1;
    }
    errno = 0;
    segredo = (argc > 2) ? strtoul(argv[2], NULL, 2) : 6UL; /* "110" */
    if (errno == ERANGE || (segredo >> n) != 0) {
        fprintf(stderr, "s deve ter no maximo %d bits\n", n);
        return 1;
    }
    unsigned long s;
    if (simon_classico(n, &s) != 0) {
        fprintf(stderr, "memoria insuficiente para n = %d\n", n);
        return 1;
    }
    printf("s encontrado = ");
    for (int i = n - 1; i >= 0; i--) putchar(((s >> i) & 1) ? '1' : '0');
    printf("  (%ld consultas)\n", consultas);
    return 0;
}
