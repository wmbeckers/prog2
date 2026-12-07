// Ex. 6 - Ordem de construção e destruição
#include "ex6.h"
#include <iostream>
#include <utility>
using namespace std;

Registro::Registro(string n) : nome(move(n)) { cout << "  [+] criado: " << nome << '\n'; }
Registro::~Registro() { cout << "  [-] destruido: " << nome << '\n'; }

Registro global("global");

int main() {
    cout << "main inicia\n";
    Registro a("A (escopo de main)");
    {
        cout << "entrando no bloco\n";
        Registro b("B (bloco interno)");
        Registro c("C (bloco interno)");
        cout << "saindo do bloco\n";
    }
    cout << "main termina\n";
}
/* SAÍDA ESPERADA (ordem)
  [+] global ... main inicia ... [+] A ... [+] B ... [+] C ... saindo do bloco
  [-] C ... [-] B ... main termina ... [-] A ... [-] global
 EXPLICAÇÃO
 Objetos locais têm duração automática: vivem na pilha até o fim do bloco em que foram declarados.
 Ao sair do escopo, o destrutor é chamado automaticamente, na ordem INVERSA da construção (LIFO),
 pois um objeto criado depois pode depender de um criado antes. O global é criado antes de main
 e destruído depois dela.
*/
