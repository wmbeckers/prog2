#include "Aluno.hpp"

#include <iostream>

Aluno::Aluno(const std::string& nome, double nota) : nome(nome), nota(nota) {}

const std::string& Aluno::getNome() const {
    return nome;
}

double Aluno::getNota() const {
    return nota;
}

void Aluno::apresentar() const {
    std::cout << "Aluno: " << nome << ", nota: " << nota << '\n';
}
