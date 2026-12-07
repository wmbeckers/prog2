#include <iostream>
#include <stdexcept>

class ContaBancaria {
private:
    int numeroConta;
    double saldo;

public:
    explicit ContaBancaria(int numero) : numeroConta(numero), saldo(0.0) {}

    int getNumeroConta() const { return numeroConta; }
    double getSaldo() const { return saldo; }

    void depositar(double valor) {
        if (valor <= 0.0) {
            throw std::invalid_argument("O deposito deve ser positivo.");
        }
        saldo += valor;
    }

    void sacar(double valor) {
        if (valor <= 0.0) {
            throw std::invalid_argument("O saque deve ser positivo.");
        }
        if (valor > saldo) {
            throw std::runtime_error("Saldo insuficiente.");
        }
        saldo -= valor;
    }
};

int main() {
    try {
        ContaBancaria conta(12345);
        conta.depositar(250.0);
        conta.sacar(70.0);
        std::cout << "Conta " << conta.getNumeroConta()
                  << " - saldo: R$ " << conta.getSaldo() << '\n';
    } catch (const std::exception& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }
}
