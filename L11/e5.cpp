#include <exception>
#include <iostream>

class ErroPersonalizado : public std::exception {
public:
    const char* what() const noexcept override {
        return "Falha demonstrativa durante a operacao.";
    }
};

class Rastreador {
private:
    const char* nome;

public:
    explicit Rastreador(const char* nome) : nome(nome) {
        std::cout << "Construtor: " << nome << '\n';
    }

    ~Rastreador() {
        std::cout << "Destrutor: " << nome << '\n';
    }
};

int somarSemFalha(int a, int b) noexcept {
    return a + b;
}

void executarOperacao() {
    Rastreador externo("objeto externo");
    {
        Rastreador interno("objeto interno");
        throw ErroPersonalizado();
    }
}

int main() {
    std::cout << "Resultado noexcept: " << somarSemFalha(2, 3) << '\n';
    try {
        executarOperacao();
    } catch (const ErroPersonalizado& erro) {
        std::cout << "Excecao capturada: " << erro.what() << '\n';
    }

    std::cout << "No stack unwinding, os objetos locais sao destruidos na "
                 "ordem inversa a construcao: primeiro interno, depois externo. "
                 "noexcept declara que a funcao nao deve propagar excecoes; "
                 "uma excecao escapando dela chama std::terminate.\n";
}
