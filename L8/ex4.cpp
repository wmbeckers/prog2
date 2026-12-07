// Ex. 4 - Cópia rasa x cópia profunda
#include "ex4.h"
#include <iostream>
using namespace std;

Inteiro::Inteiro(int v) : p(new int(v)) {}
Inteiro::Inteiro(const Inteiro& o) : p(new int(*o.p)) {}
Inteiro& Inteiro::operator=(const Inteiro& o) { if (this != &o) *p = *o.p; return *this; }
Inteiro::~Inteiro() { delete p; }
void Inteiro::set(int v) { *p = v; }
int Inteiro::get() const { return *p; }
const int* Inteiro::endereco() const { return p; }

int main() {
    Inteiro a(10);
    Inteiro b = a;
    b.set(99);
    cout << "a=" << a.get() << " (end " << a.endereco() << ")\n";
    cout << "b=" << b.get() << " (end " << b.endereco() << ")\n";  // endereços diferentes
}
/* EXPLICAÇÃO
 Cópia rasa (construtor de cópia padrão): copia o VALOR do ponteiro, não o que ele aponta.
 Se a classe tivesse só 'int* p' e nenhum construtor de cópia próprio:
     Inteiro a(10); Inteiro b = a;   // a.p == b.p  (mesmo endereço)
 Problemas:
   1. Alterar b (*b.p = 99) altera também a, pois ambos apontam para o mesmo int.
   2. Quando b é destruído, delete p libera a memória; a fica com ponteiro pendente (dangling).
      Usar a depois é comportamento indefinido.
   3. Quando a é destruído, delete p roda de novo no mesmo endereço: double free (crash).
 Cópia profunda: o construtor de cópia faz new int(*o.p), então cada objeto tem seu próprio bloco.
 Alterações e destruições ficam independentes (veja os endereços diferentes na saída).
*/
