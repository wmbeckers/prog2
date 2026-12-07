#include <iostream>
#include <stdexcept>
#include <string>

class Gato {
private:
    std::string nome;
    int idade;
    double peso;

public:
    Gato(const std::string& nome, int idade, double peso)
        : nome(nome), idade(idade), peso(0.0) {
        setPeso(peso);
    }

    const std::string& getNome() const { return nome; }
    int getIdade() const { return idade; }
    double getPeso() const { return peso; }

    void setPeso(double novoPeso) {
        if (novoPeso <= 0.0) {
            throw std::invalid_argument("O peso deve ser maior que zero.");
        }
        peso = novoPeso;
    }
};

int main() {
    try {
        Gato gato("Mimi", 3, 4.2);
        std::cout << gato.getNome() << ", " << gato.getIdade() << " anos, "
                  << gato.getPeso() << " kg\n";
        gato.setPeso(4.5);
        std::cout << "Novo peso: " << gato.getPeso() << " kg\n";
    } catch (const std::invalid_argument& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }
}