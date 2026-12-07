#include <iostream>

class Ponto {
private:
    double x;
    double y;

public:
    Ponto() : x(0.0), y(0.0) {}
    Ponto(double x, double y) : x(x), y(y) {}

    double getX() const { return x; }
    double getY() const { return y; }
};

int main() {
    Ponto origem;
    Ponto ponto(3.5, 2.0);
    std::cout << "Origem: (" << origem.getX() << ", " << origem.getY() << ")\n"
              << "Ponto: (" << ponto.getX() << ", " << ponto.getY() << ")\n";
}
