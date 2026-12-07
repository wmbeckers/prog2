#pragma once

class Contador {
    unsigned int valor;
public:
    explicit Contador(unsigned int v = 0);
    Contador& operator++();       // pré-fixado: retorna referência ao próprio objeto
    Contador operator++(int);     // pós-fixado: retorna cópia do valor antigo
    unsigned int get() const;
};
