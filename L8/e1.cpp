// Ex. 1 - MatrizDinamica: alocação dinâmica e cópia profunda
#include "ex1.h"
#include <iostream>
#include <utility>
using namespace std;

MatrizDinamica::MatrizDinamica(int l, int c) : dados(new int*[l]), linhas(l), colunas(c) {
    for (int i = 0; i < linhas; ++i) dados[i] = new int[colunas]();  // () zera
}

// Cópia profunda: aloca nova memória e copia os valores
MatrizDinamica::MatrizDinamica(const MatrizDinamica& o)
    : dados(new int*[o.linhas]), linhas(o.linhas), colunas(o.colunas) {
    for (int i = 0; i < linhas; ++i) {
        dados[i] = new int[colunas];
        for (int j = 0; j < colunas; ++j) dados[i][j] = o.dados[i][j];
    }
}

MatrizDinamica& MatrizDinamica::operator=(MatrizDinamica o) {   // regra dos três
    swap(dados, o.dados); swap(linhas, o.linhas); swap(colunas, o.colunas);
    return *this;
}

MatrizDinamica::~MatrizDinamica() {
    for (int i = 0; i < linhas; ++i) delete[] dados[i];
    delete[] dados;
}

int& MatrizDinamica::at(int i, int j) { return dados[i][j]; }

void MatrizDinamica::imprimir(const char* titulo) const {
    cout << titulo << ":\n";
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) cout << dados[i][j] << ' ';
        cout << '\n';
    }
}

int main() {
    MatrizDinamica a(2, 3);
    for (int i = 0; i < 2; ++i) for (int j = 0; j < 3; ++j) a.at(i, j) = i * 3 + j + 1;

    MatrizDinamica b = a;      // construtor de cópia
    b.at(0, 0) = 99;           // altera só a cópia
    b.at(1, 2) = -5;

    a.imprimir("Original (inalterada)");
    b.imprimir("Copia (alterada)");
}
/* EXPLICAÇÃO
 - Construtor parametrizado: aloca um vetor de ponteiros e, para cada linha, um vetor de int.
 - Destrutor: libera cada linha (delete[]) e depois o vetor de ponteiros; sem isso há vazamento.
 - Construtor de cópia: aloca NOVA memória e copia elemento a elemento (cópia profunda).
   Com a cópia padrão, 'a' e 'b' compartilhariam as mesmas linhas: alterar b mudaria a,
   e os dois destrutores liberariam o mesmo bloco (double free).
 - Incluí operator= (copy-and-swap) porque, ao definir destrutor e cópia, vale a regra dos três.
*/
