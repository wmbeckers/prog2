#include <iostream>
#include <stdexcept>
#include <string>

class Aluno {
private:
    std::string nome;
    int nota;

public:
    Aluno(const std::string& nome, int nota) : nome(nome), nota(0) {
        setNota(nota);
    }

    const std::string& getNome() const { return nome; }
    int getNota() const { return nota; }

    void setNota(int novaNota) {
        if (novaNota < 0 || novaNota > 100) {
            throw std::invalid_argument("A nota deve estar entre 0 e 100.");
        }
        nota = novaNota;
    }
};

int main() {
    try {
        Aluno aluno("Marina", 82);
        std::cout << aluno.getNome() << " - nota " << aluno.getNota() << '\n';
        aluno.setNota(90);
        std::cout << "Nota atualizada: " << aluno.getNota() << '\n';
        std::cout << "Como os atributos sao privados, alteracoes passam pelo "
                     "setter, que valida a nota e preserva os dados.\n";
    } catch (const std::invalid_argument& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }
}
