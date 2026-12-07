#pragma once
#include <string>

class Produto {
    const int codigo;
    std::string nome;
    double preco;
public:
    Produto(int c, const std::string& n, double p);
    void exibir() const;
};
