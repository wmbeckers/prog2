#include <iostream>
#include <stdexcept>

class Retangulo {
private:
    double largura;
    double altura;

public:
    Retangulo(double largura, double altura) : largura(0.0), altura(0.0) {
        setLargura(largura);
        setAltura(altura);
    }

    double getLargura() const { return largura; }
    double getAltura() const { return altura; }

    void setLargura(double novaLargura) {
        if (novaLargura <= 0.0) {
            throw std::invalid_argument("A largura deve ser positiva.");
        }
        largura = novaLargura;
    }

    void setAltura(double novaAltura) {
        if (novaAltura <= 0.0) {
            throw std::invalid_argument("A altura deve ser positiva.");
        }
        altura = novaAltura;
    }

    double calcularArea() const { return largura * altura; }
    double calcularPerimetro() const { return 2.0 * (largura + altura); }
};

int main() {
    try {
        Retangulo primeiro(4.0, 3.0);
        Retangulo segundo(5.0, 2.0);
        std::cout << "Retangulo 1: area " << primeiro.calcularArea()
                  << ", perimetro " << primeiro.calcularPerimetro() << '\n';
        std::cout << "Retangulo 2: area " << segundo.calcularArea()
                  << ", perimetro " << segundo.calcularPerimetro() << '\n';
        std::cout << "Maior area: "
                  << (primeiro.calcularArea() > segundo.calcularArea() ? 1 : 2)
                  << '\n';
    } catch (const std::invalid_argument& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }
}
