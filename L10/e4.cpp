#include <iostream>
#include <vector>

class Veiculo {
public:
    virtual ~Veiculo() {}

    virtual void emitirSom() const {
        std::cout << "Som generico de veiculo.\n";
    }
};

class Carro : public Veiculo {
public:
    void emitirSom() const override {
        std::cout << "Som de buzina do carro.\n";
    }
};

class Motocicleta : public Veiculo {
public:
    void emitirSom() const override {
        std::cout << "Som de motor da motocicleta.\n";
    }
};

class VeiculoSemVirtual {
public:
    void emitirSom() const {
        std::cout << "Som generico (sem virtual).\n";
    }
};

class CarroSemVirtual : public VeiculoSemVirtual {
public:
    void emitirSom() const {
        std::cout << "Som de buzina (chamada direta).\n";
    }
};

int main() {
    Carro carro;
    Motocicleta motocicleta;
    std::vector<const Veiculo*> veiculos{&carro, &motocicleta};

    std::cout << "Com funcao virtual:\n";
    for (const Veiculo* veiculo : veiculos) {
        veiculo->emitirSom();
    }

    std::cout << "Sem virtual, chamada pela interface base:\n";
    CarroSemVirtual carroSemVirtual;
    const VeiculoSemVirtual* base = &carroSemVirtual;
    base->emitirSom();
    std::cout << "Chamada direta no objeto derivado:\n";
    carroSemVirtual.emitirSom();

    std::cout << "Com virtual ha vinculacao dinamica (tipo real do objeto); "
                 "sem virtual a chamada e resolvida pelo tipo da expressao "
                 "(vinculacao estatica).\n";
}
