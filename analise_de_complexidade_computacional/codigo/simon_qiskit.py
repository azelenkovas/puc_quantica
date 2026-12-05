from qiskit import QuantumCircuit
from qiskit.primitives import StatevectorSampler


def oraculo_simon(s: str) -> QuantumCircuit:
    """U_f |x>|y> = |x>|y XOR f(x)>, com f(x) = f(x XOR s)."""
    n = len(s)
    qc = QuantumCircuit(2 * n, name="U_f")
    for q in range(n):                 # copia x para o 2o registrador
        qc.cx(q, q + n)
    s_rev = s[::-1]                    # no Qiskit, qubit 0 = bit da direita
    if "1" in s:
        i = s_rev.index("1")           # bit 1 mais baixo de s
        for q in range(n):
            if s_rev[q] == "1":
                qc.cx(i, q + n)        # se x_i = 1: saida recebe XOR com s
    return qc


def circuito_simon(s: str) -> QuantumCircuit:
    n = len(s)
    qc = QuantumCircuit(2 * n, n)
    qc.h(range(n))                     # 1a camada de Hadamard
    qc.barrier()
    qc.compose(oraculo_simon(s), inplace=True)  # consulta ao oraculo
    qc.barrier()
    qc.h(range(n))                     # 2a camada de Hadamard
    qc.measure(range(n), range(n))     # mede so o 1o registrador
    return qc


def resolve_gf2(ys, n):
    """Eliminacao de Gauss em GF(2): acha s != 0 com y.s = 0 p/ todo y."""
    pivo = {}                          # coluna -> linha com pivo nela
    for v in (int(y, 2) for y in ys):
        for c, p in pivo.items():
            if (v >> c) & 1:
                v ^= p
        if v:
            c = v.bit_length() - 1
            for c2 in pivo:            # mantem a forma escalonada reduzida
                if (pivo[c2] >> c) & 1:
                    pivo[c2] ^= v
            pivo[c] = v
    livres = [c for c in range(n) if c not in pivo]
    if not livres:                     # posto n  =>  s = 0
        return "0" * n
    f = livres[0]
    s = 1 << f
    for c, p in pivo.items():
        if (p >> f) & 1:
            s |= 1 << c
    return format(s, f"0{n}b")


if __name__ == "__main__":
    s_secreto = "110"
    qc = circuito_simon(s_secreto)
    resultado = StatevectorSampler().run([qc], shots=1024).result()
    contagens = resultado[0].data.c.get_counts()
    print(contagens)                   # so aparecem y com y.s = 0 (mod 2)
    print("s =", resolve_gf2(contagens.keys(), len(s_secreto)))
