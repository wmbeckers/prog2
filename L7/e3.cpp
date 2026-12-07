#include <iostream>
#include <stdexcept>

class Termometro {
private:
    double temperaturaCelsius;

public:
    Termometro() : temperaturaCelsius(25.0) {}

    double getTemperaturaCelsius() const { return temperaturaCelsius; }

    void setTemperaturaCelsius(double temperatura) {
        if (temperatura < -273.15) {
            throw std::invalid_argument("Temperatura abaixo do zero absoluto.");
        }
        temperaturaCelsius = temperatura;
    }

    double getTemperaturaFahrenheit() const {
        return temperaturaCelsius * 9.0 / 5.0 + 32.0;
    }
};

int main() {
    try {
        Termometro termometro;
        std::cout << termometro.getTemperaturaCelsius() << " C = "
                  << termometro.getTemperaturaFahrenheit() << " F\n";
        termometro.setTemperaturaCelsius(0.0);
        std::cout << termometro.getTemperaturaCelsius() << " C = "
                  << termometro.getTemperaturaFahrenheit() << " F\n";
    } catch (const std::invalid_argument& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }
}
