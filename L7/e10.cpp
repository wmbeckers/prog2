#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class Pessoa {
private:
    std::string nome;
    int idade;

public:
    Pessoa(const std::string& nome, int idade) : nome(nome), idade(0) {
        setIdade(idade);
    }

    const std::string& getNome() const { return nome; }
    int getIdade() const { return idade; }

    void setIdade(int novaIdade) {
        if (novaIdade < 0) {
            throw std::invalid_argument("A idade nao pode ser negativa.");
        }
        idade = novaIdade;
    }
};

int main() {
    try {
        std::vector<Pessoa> pessoas;
        pessoas.push_back(Pessoa("Ana", 28));
        pessoas.push_back(Pessoa("Bruno", 35));
        pessoas.push_back(Pessoa("Caio", 19));

        for (const Pessoa& pessoa : pessoas) {
            std::cout << pessoa.getNome() << " - " << pessoa.getIdade()
                      << " anos\n";
        }
    } catch (const std::invalid_argument& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }
}
