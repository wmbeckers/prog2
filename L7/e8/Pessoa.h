#ifndef PESSOA_H
#define PESSOA_H

#include <string>

class Pessoa {
private:
    std::string nome;
    int idade;

public:
    Pessoa(const std::string& nome, int idade);
    void apresentar() const;
};

#endif
