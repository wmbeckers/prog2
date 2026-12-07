#include <iostream>
#include <stdexcept>

double dividir(double dividendo, double divisor) {
    if (divisor == 0.0) {
        throw std::invalid_argument("Divisao por zero nao e permitida.");
    }
    return dividendo / divisor;
}

int main() {
    std::cout << "10 / 2 = " << dividir(10.0, 2.0) << '\n';

    try {
        std::cout << dividir(5.0, 0.0) << '\n';
    } catch (const std::invalid_argument& erro) {
        std::cout << "Erro tratado: " << erro.what() << '\n';
    }
}
