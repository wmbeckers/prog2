#pragma once

class Retangulo {
    double largura, altura;
public:
    Retangulo();                              // padrão 1x1
    Retangulo(double l, double a);            // parametrizado
    explicit Retangulo(double lado);          // quadrado
    double area() const;
    double perimetro() const;
};
