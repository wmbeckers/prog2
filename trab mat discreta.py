import re

def parse_entrada(texto):
    # Separa "f={...}" e "contradomínio={...}"
    f_str, cd_str = texto.split(";", 1)
    f_conteudo = re.search(r"\{(.*)\}", f_str).group(1)
    cd_conteudo = re.search(r"\{(.*)\}", cd_str).group(1)

    f = {}
    for par in f_conteudo.split(","):
        x, y = par.split(":")
        f[x.strip()] = y.strip()

    contradominio = {e.strip() for e in cd_conteudo.split(",")}
    return f, contradominio

def classificar(f, contradominio):
    imagens = list(f.values())

    # Injetividade: nenhuma imagem repetida
    repetidas = {y for y in imagens if imagens.count(y) > 1}
    injetora = len(repetidas) == 0

    # Sobrejetividade: todo elemento do contradomínio é atingido
    nao_atingidos = contradominio - set(imagens)
    sobrejetora = len(nao_atingidos) == 0

    bijetora = injetora and sobrejetora

    # Justificativas
    if injetora:
        j_inj = "nenhuma imagem se repete"
    else:
        grupos = [[x for x in f if f[x] == y] for y in repetidas]
        j_inj = "imagens repetidas: " + "; ".join(
            f"{'/'.join(g)} -> {f[g[0]]}" for g in grupos)

    if sobrejetora:
        j_sob = "todos os elementos do contradomínio são atingidos"
    else:
        j_sob = "não atingidos: " + ", ".join(sorted(nao_atingidos))

    sn = lambda b: "SIM" if b else "NÃO"
    print(f"Injetora: {sn(injetora)}; Sobrejetora: {sn(sobrejetora)}; Bijetora: {sn(bijetora)}.")
    print(f"Justificativa injetora: {j_inj}.")
    print(f"Justificativa sobrejetora: {j_sob}.")
    if bijetora:
        print("Justificativa bijetora: é injetora e sobrejetora ao mesmo tempo.")

if __name__ == "__main__":
    entrada = input("Digite a função: ")
    f, cd = parse_entrada(entrada)
    classificar(f, cd)
