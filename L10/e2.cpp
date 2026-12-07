#include <iostream>
#include <string>
#include <vector>

class Veiculo {
public:
    virtual ~Veiculo() {}

    virtual void emitirSom() const {
        std::cout << "O motor do veiculo faz um ruido generico.\n";
    }
};

class Carro : public Veiculo {
public:
    void emitirSom() const override {
        std::cout << "Carro: bii bii!\n";
    }
};

class Motocicleta : public Veiculo {
public:
    void emitirSom() const override {
        std::cout << "Motocicleta: vrum vrum!\n";
    }
};

int main() {
    Veiculo veiculo;
    Carro carro;
    Motocicleta motocicleta;
    std::vector<const Veiculo*> veiculos{&veiculo, &carro, &motocicleta};

    for (const Veiculo* item : veiculos) {
        item->emitirSom();
    }
}
