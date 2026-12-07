#pragma once

class MatrizDinamica {
    int** dados;
    int linhas, colunas;
public:
    MatrizDinamica(int l, int c);
    MatrizDinamica(const MatrizDinamica& o);             // cópia profunda
    MatrizDinamica& operator=(MatrizDinamica o);         // copy-and-swap
    ~MatrizDinamica();
    int& at(int i, int j);
    void imprimir(const char* titulo) const;
};
