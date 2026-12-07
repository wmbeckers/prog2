#include <iostream>
#include <string>

class Funcionario {
public:
    std::string nome;

protected:
    double salario;

private:
    std::string documento;

public:
    Funcionario(const std::string& nome, double salario,
                const std::string& documento)
        : nome(nome), salario(salario), documento(documento) {}
};

class Gerente : public Funcionario {
public:
    Gerente(const std::string& nome, double salario,
            const std::string& documento)
        : Funcionario(nome, salario, documento) {}

    void apresentarDadosAcessiveis() const {
        std::cout << "Nome (public): " << nome << '\n';
        std::cout << "Salario (protected, acessivel na derivada): "
                  << salario << '\n';
        // documento nao pode ser acessado aqui: e private em Funcionario.
    }
};

int main() {
    Gerente gerente("Luiza", 8500.0, "000.000.000-00");
    gerente.apresentarDadosAcessiveis();
    std::cout << "Nome acessado no main: " << gerente.nome << '\n';

    // gerente.salario;   // Erro: protected nao e acessivel no main.
    // gerente.documento; // Erro: private nao e acessivel no main.
    std::cout << "Em heranca public: public continua public, protected "
                 "continua protegido e private nao e acessivel a derivadas.\n";
}
