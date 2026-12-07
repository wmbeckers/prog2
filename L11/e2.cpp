#include <iostream>

namespace {

int dobrar(int valor) {
    return valor * 2;
}

}  // namespace

int main() {
    std::cout << "O dobro de 21 e " << dobrar(21) << ".\n";
    std::cout << "A funcao auxiliar no namespace anonimo tem ligacao interna "
                 "e so pode ser usada neste arquivo.\n";
}
