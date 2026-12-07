# -*- coding: utf-8 -*-
"""Sistema de análise de infraestrutura - Matemática Discreta (2º Trabalho)."""
import math

# ---------------------------------------------------------------- DADOS
VERTICES_INICIAIS = {
    "A": "Administração", "B": "Biblioteca", "C": "Laboratório 1",
    "D": "Laboratório 2", "E": "Secretaria", "F": "Coordenação",
    "G": "Auditório", "H": "Data Center",
}
ARESTAS_INICIAIS = [
    ("A", "B", 4), ("B", "C", 2), ("A", "C", 3), ("B", "D", 5),
    ("C", "D", 6), ("C", "E", 7), ("D", "E", 2), ("D", "F", 4),
    ("E", "F", 3), ("E", "G", 6), ("F", "G", 2), ("F", "H", 7),
    ("G", "H", 3), ("D", "H", 9), ("B", "E", 8),
]

estado = {
    "vertices": dict(VERTICES_INICIAIS),
    "arestas": list(ARESTAS_INICIAIS),
    "equipamentos": 17, "unidades": 6,
    "total_func": 30, "redes": 18, "seguranca": 15, "ambas": 8,
    "equipe": 5,
    "p": 2.0, "q": 1.0, "a0": 1.0, "a1": 2.0, "n_hom": 10,
    "r": 2.0, "c": 4.0, "b0": 3.0, "n_nao": 10,
}


# ---------------------------------------------------------------- ENTRADA
def ler_int(msg, minimo=None, maximo=None, padrao=None):
    """Lê inteiro validado. Enter mantém o valor padrão (se existir)."""
    while True:
        txt = input(f"{msg}" + (f" [{padrao}]" if padrao is not None else "") + ": ").strip()
        if txt == "" and padrao is not None:
            return padrao
        try:
            v = int(txt)
        except ValueError:
            print("  Entrada inválida: digite um número inteiro.")
            continue
        if minimo is not None and v < minimo:
            print(f"  O valor deve ser >= {minimo}.")
            continue
        if maximo is not None and v > maximo:
            print(f"  O valor deve ser <= {maximo}.")
            continue
        return v


def ler_float(msg, padrao=None):
    """Lê número real (float) validado. Enter mantém o valor padrão."""
    while True:
        sufixo = f" [{padrao:g}]" if padrao is not None else ""
        txt = input(f"{msg}{sufixo}: ").strip().replace(",", ".")
        if txt == "" and padrao is not None:
            return float(padrao)
        try:
            return float(txt)
        except ValueError:
            print("  Entrada inválida: digite um número.")


def ler_vertice(msg):
    while True:
        v = input(msg + ": ").strip().upper()
        if v in estado["vertices"]:
            return v
        print(f"  Vértice inexistente. Opções: {', '.join(sorted(estado['vertices']))}")


def sim_nao(msg):
    while True:
        r = input(msg + " (s/n): ").strip().lower()
        if r in ("s", "n"):
            return r == "s"
        print("  Responda s ou n.")


# ---------------------------------------------------------------- GRAFO (auxiliares)
def lista_adjacencia():
    adj = {v: [] for v in sorted(estado["vertices"])}
    for u, v, c in estado["arestas"]:
        adj[u].append((v, c))
        adj[v].append((u, c))
    for v in adj:
        adj[v].sort()
    return adj


def matriz_adjacencia():
    vs = sorted(estado["vertices"])
    idx = {v: i for i, v in enumerate(vs)}
    m = [[0] * len(vs) for _ in vs]
    for u, v, c in estado["arestas"]:
        m[idx[u]][idx[v]] = c
        m[idx[v]][idx[u]] = c
    return vs, m


def graus():
    adj = lista_adjacencia()
    return {v: len(adj[v]) for v in adj}


def componente(inicio, adj):
    visitados, fila = {inicio}, [inicio]
    while fila:
        u = fila.pop(0)
        for w, _ in adj[u]:
            if w not in visitados:
                visitados.add(w)
                fila.append(w)
    return visitados


def eh_conexo():
    adj = lista_adjacencia()
    if not adj:
        return False
    return len(componente(sorted(adj)[0], adj)) == len(adj)


def tem_ciclo():
    """Detecta ciclo em grafo simples não direcionado (DFS com pai)."""
    adj = lista_adjacencia()
    visitados = set()
    for raiz in sorted(adj):
        if raiz in visitados:
            continue
        pilha = [(raiz, None)]
        visitados.add(raiz)
        while pilha:
            u, pai = pilha.pop()
            for w, _ in adj[u]:
                if w == pai:
                    continue
                if w in visitados:
                    return True
                visitados.add(w)
                pilha.append((w, u))
    return False


def achar_ciclo():
    """Retorna uma lista de vértices formando um ciclo, ou None."""
    adj = lista_adjacencia()
    visitados, pai = set(), {}
    for raiz in sorted(adj):
        if raiz in visitados:
            continue
        pilha = [(raiz, None)]
        while pilha:
            u, p = pilha.pop()
            if u in visitados:
                continue
            visitados.add(u)
            pai[u] = p
            for w, _ in adj[u]:
                if w == p:
                    continue
                if w in visitados:
                    # reconstrói ciclo u -> ... -> w pelos pais
                    caminho_u, x = [], u
                    while x is not None:
                        caminho_u.append(x)
                        x = pai[x]
                    if w in caminho_u:
                        return caminho_u[:caminho_u.index(w) + 1] + [caminho_u[0]]
                    return [u, w, u]
                pilha.append((w, u))
    return None


def caminho_bfs(origem, destino):
    adj = lista_adjacencia()
    pai = {origem: None}
    fila = [origem]
    while fila:
        u = fila.pop(0)
        if u == destino:
            break
        for w, _ in adj[u]:
            if w not in pai:
                pai[w] = u
                fila.append(w)
    if destino not in pai:
        return None
    cam, x = [], destino
    while x is not None:
        cam.append(x)
        x = pai[x]
    return cam[::-1]


def custo_do_caminho(cam):
    adj = lista_adjacencia()
    total = 0
    for a, b in zip(cam, cam[1:]):
        total += dict(adj[a])[b]
    return total


def ciclo_hamiltoniano():
    adj = lista_adjacencia()
    vs = sorted(adj)
    n = len(vs)
    if n < 3:
        return None
    viz = {v: {w for w, _ in adj[v]} for v in vs}
    inicio = vs[0]
    caminho = [inicio]

    def busca():
        if len(caminho) == n:
            return inicio in viz[caminho[-1]]
        for w in sorted(viz[caminho[-1]]):
            if w not in caminho:
                caminho.append(w)
                if busca():
                    return True
                caminho.pop()
        return False

    return caminho + [inicio] if busca() else None


# ---------------------------------------------------------------- 1. CASA DOS POMBOS
def casa_dos_pombos():
    print("\n=== Princípio da Casa dos Pombos ===")
    n = ler_int("Número de equipamentos", 0, padrao=estado["equipamentos"])
    k = ler_int("Número de unidades", 1, padrao=estado["unidades"])
    estado["equipamentos"], estado["unidades"] = n, k
    minimo = (n + k - 1) // k  # teto de n/k
    print(f"Cálculo: teto({n}/{k}) = {minimo}")
    print(f"Pelo menos uma unidade recebe no mínimo {minimo} equipamento(s).")


# ---------------------------------------------------------------- 2. INCLUSÃO-EXCLUSÃO
def inclusao_exclusao():
    print("\n=== Princípio da Inclusão-Exclusão ===")
    while True:
        total = ler_int("Total de funcionários", 0, padrao=estado["total_func"])
        redes = ler_int("Especializados em redes", 0, padrao=estado["redes"])
        seg = ler_int("Especializados em segurança", 0, padrao=estado["seguranca"])
        ambas = ler_int("Especializados em ambas", 0, padrao=estado["ambas"])
        erros = []
        if redes > total:
            erros.append("redes > total")
        if seg > total:
            erros.append("segurança > total")
        if ambas > redes or ambas > seg:
            erros.append("interseção maior que um dos conjuntos")
        uniao = redes + seg - ambas
        if uniao > total:
            erros.append(f"união ({uniao}) maior que o total")
        if erros:
            print("  Dados inconsistentes: " + "; ".join(erros) + ". Digite novamente.")
            continue
        break
    estado.update(total_func=total, redes=redes, seguranca=seg, ambas=ambas)
    print(f"|R ∪ S| = {redes} + {seg} - {ambas} = {uniao}")
    print(f"Somente redes     = {redes} - {ambas} = {redes - ambas}")
    print(f"Somente segurança = {seg} - {ambas} = {seg - ambas}")
    print(f"Nenhum dos dois   = {total} - {uniao} = {total - uniao}")


# ---------------------------------------------------------------- 3. COMBINAÇÕES
def calc_comb(n, k):
    k = min(k, n - k)
    r = 1
    for i in range(1, k + 1):
        r = r * (n - k + i) // i
    return r


def combinacoes():
    print("\n=== Combinações ===")
    n = ler_int("Número de funcionários", 0, padrao=estado["total_func"])
    k = ler_int("Tamanho da equipe", 0, n, padrao=min(estado["equipe"], n))
    estado["equipe"] = k
    print(f"C({n},{k}) = {n}! / ({k}! * {n - k}!) = {calc_comb(n, k)} equipes possíveis")


# ---------------------------------------------------------------- 4. RECORRÊNCIA HOMOGÊNEA
def recorrencia_homogenea():
    print("\n=== Recorrência homogênea: a(n) = p*a(n-1) + q*a(n-2) ===")
    p = ler_float("p", padrao=estado["p"])
    q = ler_float("q", padrao=estado["q"])
    a0 = ler_float("a(0)", padrao=estado["a0"])
    a1 = ler_float("a(1)", padrao=estado["a1"])
    n = ler_int("Quantidade de termos", 1, 200, padrao=estado["n_hom"])
    estado.update(p=p, q=q, a0=a0, a1=a1, n_hom=n)
    seq = [a0, a1][:n]
    while len(seq) < n:
        seq.append(p * seq[-1] + q * seq[-2])
    print("Sequência:", [round(x, 6) if not float(x).is_integer() else int(x) for x in seq])
    print(f"Equação característica: r^2 - ({p:g})r - ({q:g}) = 0")
    disc = p * p + 4 * q
    print(f"Discriminante = ({p:g})^2 + 4*({q:g}) = {disc:g}")
    eps = 1e-9
    if disc > eps:
        s = math.sqrt(disc)
        r1, r2 = (p + s) / 2, (p - s) / 2
        # A + B = a0 ; A*r1 + B*r2 = a1
        B = (a1 - a0 * r1) / (r2 - r1)
        A = a0 - B
        print(f"Raízes reais distintas: r1 = {r1:.4f}, r2 = {r2:.4f}")
        print(f"Solução: a(n) = {A:.4f}*({r1:.4f})^n + {B:.4f}*({r2:.4f})^n")
        conf = [A * r1 ** i + B * r2 ** i for i in range(min(n, 5))]
        print("Conferência (primeiros termos):", [round(x, 4) for x in conf])
    elif abs(disc) <= eps:
        r = p / 2
        print(f"Raiz real repetida: r = {r:.4f}")
        if abs(r) <= eps:
            print("Raiz nula: a(n) = 0 para n >= 2 (a(0) e a(1) definem os dois primeiros termos).")
        else:
            A = a0
            B = a1 / r - a0
            print(f"Solução: a(n) = ({A:.4f} + {B:.4f}*n)*({r:.4f})^n")
            conf = [(A + B * i) * r ** i for i in range(min(n, 5))]
            print("Conferência (primeiros termos):", [round(x, 4) for x in conf])
    else:
        print("Discriminante negativo: raízes complexas (fora do escopo pedido).")
        print("A sequência foi gerada normalmente, mas não há solução com raízes reais.")


# ---------------------------------------------------------------- 5. RECORRÊNCIA NÃO-HOMOGÊNEA
def recorrencia_nao_homogenea():
    print("\n=== Recorrência não-homogênea: b(n) = r*b(n-1) + c ===")
    r = ler_float("r", padrao=estado["r"])
    c = ler_float("c", padrao=estado["c"])
    b0 = ler_float("b(0)", padrao=estado["b0"])
    n = ler_int("Quantidade de termos", 1, 200, padrao=estado["n_nao"])
    estado.update(r=r, c=c, b0=b0, n_nao=n)
    seq = [b0]
    while len(seq) < n:
        seq.append(r * seq[-1] + c)
    print("Sequência:", [round(x, 6) if not float(x).is_integer() else int(x) for x in seq])
    eps = 1e-9
    if abs(r - 1.0) > eps:
        k = c / (r - 1)
        print("r != 1: b(n) = r^n * (b(0) + c/(r-1)) - c/(r-1)")
        print(f"        b(n) = ({r:g})^n * ({b0 + k:.4f}) - ({k:.4f})")
        conf = [r ** i * (b0 + k) - k for i in range(min(n, 5))]
    else:
        print(f"r = 1: b(n) = b(0) + n*c = {b0:g} + ({c:g})*n")
        conf = [b0 + c * i for i in range(min(n, 5))]
    print("Conferência (primeiros termos):", [round(x, 4) for x in conf])


# ---------------------------------------------------------------- 6. REPRESENTAÇÃO
def exibir_representacoes():
    vs, m = matriz_adjacencia()
    print("\nMatriz de adjacência (valores = custo, 0 = sem aresta):")
    print("     " + " ".join(f"{v:>3}" for v in vs))
    for v, linha in zip(vs, m):
        print(f"  {v}  " + " ".join(f"{x:>3}" for x in linha))
    print("\nLista de adjacência:")
    for v, viz in lista_adjacencia().items():
        print(f"  {v} ({estado['vertices'][v]}): " + (", ".join(f"{w}({c})" for w, c in viz) or "-"))
    print(f"\nVértices: {len(estado['vertices'])} | Arestas: {len(estado['arestas'])}")


def aresta_existe(u, v):
    return any({u, v} == {a, b} for a, b, _ in estado["arestas"])


def representar_grafo():
    while True:
        print("\n=== Representação de grafos ===")
        print("1) Exibir matriz e lista  2) Adicionar vértice  3) Adicionar aresta")
        print("4) Remover aresta  5) Restaurar dados iniciais  0) Voltar")
        op = input("Opção: ").strip()
        if op == "1":
            exibir_representacoes()
        elif op == "2":
            vid = input("Identificador do vértice: ").strip().upper()
            if not vid:
                print("  Identificador vazio.")
            elif vid in estado["vertices"]:
                print("  Vértice já existe.")
            else:
                estado["vertices"][vid] = input("Nome da unidade: ").strip() or vid
                print("  Vértice cadastrado.")
        elif op == "3":
            u = ler_vertice("Vértice 1")
            v = ler_vertice("Vértice 2")
            if u == v:
                print("  Laços não são permitidos.")
            elif aresta_existe(u, v):
                print("  Aresta paralela não é permitida (já existe).")
            else:
                c = ler_int("Custo", 1)
                estado["arestas"].append((u, v, c))
                print("  Aresta cadastrada.")
        elif op == "4":
            u = ler_vertice("Vértice 1")
            v = ler_vertice("Vértice 2")
            antes = len(estado["arestas"])
            estado["arestas"] = [e for e in estado["arestas"] if {e[0], e[1]} != {u, v}]
            print("  Aresta removida." if len(estado["arestas"]) < antes else "  Aresta não encontrada.")
        elif op == "5":
            estado["vertices"] = dict(VERTICES_INICIAIS)
            estado["arestas"] = list(ARESTAS_INICIAIS)
            print("  Grafo restaurado.")
        elif op == "0":
            return
        else:
            print("  Opção inválida.")


# ---------------------------------------------------------------- 7. GRAUS
def calcular_graus():
    print("\n=== Graus dos vértices ===")
    g = graus()
    if not g:
        print("Grafo vazio.")
        return
    for v in sorted(g):
        print(f"  grau({v}) = {g[v]}")
    maior, menor = max(g.values()), min(g.values())
    print("Maior grau:", maior, [v for v in sorted(g) if g[v] == maior])
    print("Menor grau:", menor, [v for v in sorted(g) if g[v] == menor])
    soma = sum(g.values())
    m = len(estado["arestas"])
    print(f"Soma dos graus = {soma}; 2 * |E| = {2 * m}")
    print("Handshaking lemma verificado." if soma == 2 * m else "ERRO: soma difere de 2|E|!")


# ---------------------------------------------------------------- 8. CAMINHOS / CICLOS
def analisar_caminhos():
    print("\n=== Caminhos, ciclos e conectividade ===")
    if not estado["vertices"]:
        print("Grafo vazio.")
        return
    o = ler_vertice("Origem")
    d = ler_vertice("Destino")
    cam = caminho_bfs(o, d)
    if cam:
        print(f"Caminho {o}->{d} (menos arestas): {' -> '.join(cam)} | custo = {custo_do_caminho(cam)}")
    else:
        print(f"Não existe caminho entre {o} e {d}.")
    ciclo = achar_ciclo()
    print("Ciclo encontrado:", " -> ".join(ciclo) if ciclo else "o grafo não possui ciclos.")
    conexo = eh_conexo()
    print("Conectividade:", "grafo conexo" if conexo else "grafo DESCONEXO")
    if not conexo:
        adj = lista_adjacencia()
        vistos, k = set(), 0
        for v in sorted(adj):
            if v not in vistos:
                comp = componente(v, adj)
                vistos |= comp
                k += 1
                print(f"  Componente {k}: {sorted(comp)}")
    g = graus()
    impares = [v for v in sorted(g) if g[v] % 2]
    print(f"Vértices de grau ímpar: {impares if impares else 'nenhum'}")
    if not conexo:
        print("Euleriano: não se aplica (grafo desconexo).")
    elif not impares:
        print("Euleriano: existe CIRCUITO euleriano (todos os graus são pares).")
    elif len(impares) == 2:
        print(f"Euleriano: existe TRILHA euleriana aberta entre {impares[0]} e {impares[1]}.")
    else:
        print("Euleriano: não existe trilha nem circuito euleriano.")
    ham = ciclo_hamiltoniano()
    print("Ciclo hamiltoniano:", " -> ".join(ham) if ham else "não encontrado.")


# ---------------------------------------------------------------- 9. BFS / DFS
def buscas_grafo():
    print("\n=== Buscas BFS e DFS ===")
    if not estado["vertices"]:
        print("Grafo vazio.")
        return
    ini = ler_vertice("Vértice inicial")
    adj = lista_adjacencia()
    # BFS com fila
    visitados, fila, ordem = {ini}, [ini], []
    while fila:
        u = fila.pop(0)
        ordem.append(u)
        for w, _ in adj[u]:
            if w not in visitados:
                visitados.add(w)
                fila.append(w)
    print("BFS (fila):  ", " -> ".join(ordem))
    # DFS com pilha
    visitados, pilha, ordem = set(), [ini], []
    while pilha:
        u = pilha.pop()
        if u in visitados:
            continue
        visitados.add(u)
        ordem.append(u)
        for w, _ in sorted(adj[u], reverse=True):
            if w not in visitados:
                pilha.append(w)
    print("DFS (pilha): ", " -> ".join(ordem))
    n = len(estado["vertices"])
    if len(ordem) < n:
        print(f"Vértices não alcançados: {sorted(set(adj) - set(ordem))}")


# ---------------------------------------------------------------- 10. ÁRVORES
def verificar_arvore():
    print("\n=== Verificação de árvore ===")
    n, m = len(estado["vertices"]), len(estado["arestas"])
    conexo, ciclo = eh_conexo(), tem_ciclo()
    print(f"V = {n}, E = {m}, V-1 = {n - 1}")
    print(f"Conexo: {'sim' if conexo else 'não'} | Acíclico: {'sim' if not ciclo else 'não'} | E = V-1: {'sim' if m == n - 1 else 'não'}")
    if conexo and not ciclo and m == n - 1:
        print("O grafo É uma árvore.")
    else:
        print("O grafo NÃO é uma árvore.")
    if conexo:
        print(f"Uma árvore geradora deste grafo conexo possui V-1 = {n - 1} arestas "
              f"(devem ser removidas {m - (n - 1)} arestas).")
    else:
        print("Grafo desconexo: não possui árvore geradora única (apenas floresta geradora).")


# ---------------------------------------------------------------- 11. AGM
def kruskal():
    print("\n--- Kruskal ---")
    pai = {v: v for v in estado["vertices"]}

    def achar(x):
        while pai[x] != x:
            pai[x] = pai[pai[x]]
            x = pai[x]
        return x

    ordenadas = sorted(estado["arestas"], key=lambda e: (e[2], e[0], e[1]))
    aceitas, rejeitadas, total = [], [], 0
    for u, v, c in ordenadas:
        ru, rv = achar(u), achar(v)
        if ru != rv:
            pai[ru] = rv
            aceitas.append((u, v, c))
            total += c
            print(f"  Analisa {u}-{v} (custo {c}): ACEITA")
        else:
            rejeitadas.append((u, v, c))
            print(f"  Analisa {u}-{v} (custo {c}): REJEITADA (formaria ciclo)")
    print("Arestas rejeitadas:", [f"{u}-{v}({c})" for u, v, c in rejeitadas])
    return aceitas, total


def prim(inicio):
    print(f"\n--- Prim (início em {inicio}) ---")
    adj = lista_adjacencia()
    na_arvore = {inicio}
    aceitas, rejeitadas, total = [], [], 0
    arestas_usadas = set()

    while len(na_arvore) < len(adj):
        fronteira = []
        for u in sorted(na_arvore):
            for v, c in adj[u]:
                par = frozenset((u, v))
                if v not in na_arvore:
                    fronteira.append((c, u, v))
                elif par not in arestas_usadas:
                    arestas_usadas.add(par)
                    rejeitadas.append((u, v, c))
                    print(f"  Analisa {u}-{v} (custo {c}): REJEITADA (vértices já na árvore)")

        if not fronteira:
            break

        fronteira.sort()
        c, u, v = fronteira[0]
        arestas_usadas.add(frozenset((u, v)))
        na_arvore.add(v)
        aceitas.append((u, v, c))
        total += c
        print(f"  Analisa {u}-{v} (custo {c}): ACEITA")

    for u, v, c in sorted(estado["arestas"], key=lambda e: (e[2], e[0], e[1])):
        par = frozenset((u, v))
        if par not in arestas_usadas:
            arestas_usadas.add(par)
            rejeitadas.append((u, v, c))
            print(f"  Analisa {u}-{v} (custo {c}): REJEITADA (vértices já na árvore)")

    print("Arestas rejeitadas:", [f"{u}-{v}({c})" for u, v, c in rejeitadas])
    return aceitas, total


def arvore_geradora_minima():
    print("\n=== Árvores geradoras mínimas ===")
    if not estado["vertices"]:
        print("Grafo vazio.")
        return
    if not eh_conexo():
        print("O grafo é desconexo: não existe árvore geradora para todos os vértices.")
        return
    ak, tk = kruskal()
    print("Arestas aceitas:", [f"{u}-{v}({c})" for u, v, c in ak], f"| Custo total = {tk}")
    ini = sorted(estado["vertices"])[0]
    ap, tp = prim(ini)
    print("Arestas aceitas:", [f"{u}-{v}({c})" for u, v, c in ap], f"| Custo total = {tp}")
    print("\n--- Comparação ---")
    print(f"Kruskal: custo {tk}, {len(ak)} arestas | Prim: custo {tp}, {len(ap)} arestas")
    print("Os custos totais são iguais (custo mínimo único)." if tk == tp else "ATENÇÃO: custos diferentes!")
    if {frozenset(e[:2]) for e in ak} == {frozenset(e[:2]) for e in ap}:
        print("As duas árvores têm exatamente as mesmas arestas.")
    else:
        print("As árvores diferem em arestas, mas têm o mesmo custo (empates de peso).")


# ---------------------------------------------------------------- MENU
MENU = {
    1: ("Princípio da Casa dos Pombos", casa_dos_pombos),
    2: ("Princípio da Inclusão-Exclusão", inclusao_exclusao),
    3: ("Combinações", combinacoes),
    4: ("Recorrência homogênea", recorrencia_homogenea),
    5: ("Recorrência não-homogênea", recorrencia_nao_homogenea),
    6: ("Representação de grafos", representar_grafo),
    7: ("Graus dos vértices", calcular_graus),
    8: ("Caminhos, ciclos e conectividade", analisar_caminhos),
    9: ("Buscas BFS e DFS", buscas_grafo),
    10: ("Verificação de árvores", verificar_arvore),
    11: ("Árvores geradoras mínimas", arvore_geradora_minima),
}


def main():
    while True:
        print("\n========== MENU ==========")
        for k, (nome, _) in MENU.items():
            print(f"{k:>2} - {nome}")
        print(" 0 - Encerrar")
        op = ler_int("Escolha", 0, 11)
        if op == 0:
            print("Encerrando.")
            break
        try:
            MENU[op][1]()
        except (EOFError, KeyboardInterrupt):
            print("\nOperação interrompida.")
            break


if __name__ == "__main__":
    main()
