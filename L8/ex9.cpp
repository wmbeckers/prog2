// Ex. 9 - Sobrecarga de + e * em Vetor3D
#include "ex9.h"
#include <iostream>
using namespace std;

Vetor3D::Vetor3D(double x, double y, double z) : x(x), y(y), z(z) {}
Vetor3D Vetor3D::operator+(const Vetor3D& o) const { return Vetor3D(x + o.x, y + o.y, z + o.z); }
double Vetor3D::operator*(const Vetor3D& o) const { return x * o.x + y * o.y + z * o.z; }
void Vetor3D::imprimir() const { cout << '(' << x << ", " << y << ", " << z << ")\n"; }

int main() {
    Vetor3D a(1, 2, 3), b(4, 5, 6);
    Vetor3D s = a + b;
    double d = a * b;
    cout << "a + b = "; s.imprimir();           // (5, 7, 9)
    cout << "a * b = " << d << '\n';            // 1*4 + 2*5 + 3*6 = 32
    Vetor3D i(1, 0, 0), j(0, 1, 0);
    cout << "i * j = " << i * j << " (ortogonais)\n";
}
/* EXPLICAÇÃO
 - Soma: vetor resultante, componente a componente (regra do paralelogramo).
 - Produto escalar: número (escalar) = |a||b|cos(θ). Vale 0 para vetores perpendiculares e mede o
   quanto um vetor "aponta" na direção do outro. Por isso o retorno é double, não Vetor3D.
 - A sobrecarga permite escrever 'a + b' e 'a * b' como na matemática, em vez de
   a.somar(b) ou a.produtoEscalar(b): código mais legível e próximo do domínio do problema.
*/
