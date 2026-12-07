// Ex. 2 - Construtores sobrecarregados
#include "ex2.h"
#include <iostream>
using namespace std;

Retangulo::Retangulo() : largura(1), altura(1) {}
Retangulo::Retangulo(double l, double a) : largura(l), altura(a) {}
Retangulo::Retangulo(double lado) : largura(lado), altura(lado) {}
double Retangulo::area() const { return largura * altura; }
double Retangulo::perimetro() const { return 2 * (largura + altura); }

int main() {
    Retangulo r1;            // 1x1
    Retangulo r2(3, 5);      // 3x5
    Retangulo r3(4);         // quadrado 4x4
    cout << "r1: area=" << r1.area() << " perimetro=" << r1.perimetro() << '\n';
    cout << "r2: area=" << r2.area() << " perimetro=" << r2.perimetro() << '\n';
    cout << "r3: area=" << r3.area() << " perimetro=" << r3.perimetro() << '\n';
}
/* EXPLICAÇÃO
 O compilador escolhe o construtor pelo número/tipo dos argumentos. 'explicit' no construtor de
 um argumento evita conversões implícitas indesejadas (ex.: Retangulo r = 4;).
*/
