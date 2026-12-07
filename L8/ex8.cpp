// Ex. 8 - Sobrecarga de ++ (pré e pós-fixado)
#include "ex8.h"
#include <iostream>
using namespace std;

Contador::Contador(unsigned int v) : valor(v) {}

Contador& Contador::operator++() {          // PRÉ: incrementa e retorna o próprio objeto
    ++valor;
    return *this;
}

Contador Contador::operator++(int) {        // PÓS: o int é só um marcador
    Contador antigo = *this;
    ++valor;
    return antigo;
}

unsigned int Contador::get() const { return valor; }

int main() {
    Contador c(5);
    cout << "Inicial: " << c.get() << '\n';

    Contador r1 = ++c;
    cout << "++c  -> retornou " << r1.get() << ", c agora = " << c.get() << '\n';

    Contador r2 = c++;
    cout << "c++  -> retornou " << r2.get() << ", c agora = " << c.get() << '\n';
}
/* SAÍDA: ++c retorna 6 (c=6); c++ retorna 6 (valor antigo) e c passa a 7.
 EXPLICAÇÃO
 - Pré: incrementa e devolve o objeto já incrementado, por referência (sem cópia).
 - Pós: precisa devolver o valor ANTES do incremento, então guarda uma cópia e a retorna por valor;
   por isso é um pouco mais custoso. O parâmetro 'int' não usado só distingue as assinaturas.
 - O valor é unsigned para garantir inteiro não negativo.
*/
