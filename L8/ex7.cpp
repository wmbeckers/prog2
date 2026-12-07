// Ex. 7 - Sobrecarga de funções
#include "ex7.h"
#include <iostream>
using namespace std;

double calcularArea(double lado)                              { return lado * lado; }
double calcularArea(double largura, double altura)            { return largura * altura; }
double calcularArea(TagTriangulo, double base, double altura) { return base * altura / 2; }

int main() {
    cout << "Quadrado 4:      " << calcularArea(4.0) << '\n';
    cout << "Retangulo 3x5:   " << calcularArea(3.0, 5.0) << '\n';
    cout << "Triangulo 6x4:   " << calcularArea(triangulo, 6.0, 4.0) << '\n';
}
/* EXPLICAÇÃO
 ATENÇÃO: retângulo (largura, altura) e triângulo (base, altura) têm a mesma assinatura
 (double, double). Isso NÃO é sobrecarga válida (erro de redefinição). Para resolver sem mudar o
 sentido, adicionei um parâmetro-etiqueta (TagTriangulo) ao triângulo. Alternativas: usar int
 num e double no outro (frágil: chamadas mistas ficam ambíguas) ou nomes diferentes.
 Como o compilador diferencia: pela LISTA DE PARÂMETROS (quantidade, tipos, ordem), na resolução de
 sobrecarga, usando a melhor correspondência dos argumentos.
 O tipo de retorno não entra na assinatura: na chamada 'calcularArea(2.0);' o compilador não sabe
 qual retorno você quer usar, então 'int f(double)' e 'double f(double)' seriam ambíguas.
*/
