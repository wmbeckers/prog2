#include "Pessoa.h"

#include <iostream>

Pessoa::Pessoa(const std::string& nome, int idade) : nome(nome), idade(idade) {}

void Pessoa::apresentar() const {
    std::cout << "Pessoa: " << nome << ", " << idade << " anos\n";
}
