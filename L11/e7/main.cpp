#include "Quiz.hpp"

#include <iostream>

int main() {
    try {
        JogoPerguntas::executar(std::cin, std::cout);
    } catch (const JogoPerguntas::EntradaInvalida& erro) {
        std::cerr << "Entrada invalida: " << erro.what() << '\n';
        return 1;
    }
}
