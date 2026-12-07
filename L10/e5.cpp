#include <cmath>
#include <iostream>
#include <memory>
#include <vector>

const double PI = 3.14159265358979323846;

class FormaGeometrica {
public:
    virtual ~FormaGeometrica() {}
    virtual double calcularArea() const = 0;
    virtual double calcularPerimetro() const = 0;
};

class Retangulo : public FormaGeometrica {
private:
    double largura;
    double altura;

public:
    Retangulo(double largura, double altura)
        : largura(largura), altura(altura) {}

    double calcularArea() const override { return largura * altura; }
    double calcularPerimetro() const override {
        return 2.0 * (largura + altura);
    }
};

class Circulo : public FormaGeometrica {
private:
    double raio;

public:
    explicit Circulo(double raio) : raio(raio) {}

    double calcularArea() const override { return PI * raio * raio; }
    double calcularPerimetro() const override { return 2.0 * PI * raio; }
};

int main() {
    std::vector<std::unique_ptr<FormaGeometrica>> formas;
    formas.push_back(std::unique_ptr<FormaGeometrica>(new Retangulo(4.0, 3.0)));
    formas.push_back(std::unique_ptr<FormaGeometrica>(new Circulo(2.0)));

    for (const std::unique_ptr<FormaGeometrica>& forma : formas) {
        std::cout << "Area: " << forma->calcularArea()
                  << ", perimetro: " << forma->calcularPerimetro() << '\n';
    }

    std::cout << "FormaGeometrica e abstrata porque possui funcoes virtuais "
                 "puras sem implementacao; somente classes concretas podem "
                 "ser instanciadas.\n";
}
