#include <iostream>
#include <string>

class Veiculo {
public:
    std::string marca;
};

class Carro : public Veiculo {
public:
    int numeroPortas;
};

int main() {
    Carro carro;
    carro.marca = "Toyota";
    carro.numeroPortas = 4;

    std::cout << "Marca: " << carro.marca << "\nNumero de portas: "
              << carro.numeroPortas << '\n';
}
