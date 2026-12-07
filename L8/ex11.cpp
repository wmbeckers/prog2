// Ex. 11 - =default e =delete, com movimentação
#include "ex11.h"
#include <cstring>
#include <iostream>
#include <utility>
using namespace std;

StringSegura::StringSegura(const char* s) : dados(new char[strlen(s) + 1]), tam(strlen(s)) {
    memcpy(dados, s, tam + 1);
}

StringSegura::~StringSegura() { delete[] dados; }

StringSegura::StringSegura(StringSegura&& o) noexcept : dados(o.dados), tam(o.tam) {
    o.dados = nullptr; o.tam = 0;
}

StringSegura& StringSegura::operator=(StringSegura&& o) noexcept {
    if (this != &o) {
        delete[] dados;
        dados = o.dados; tam = o.tam;
        o.dados = nullptr; o.tam = 0;
    }
    return *this;
}

const char* StringSegura::c_str() const { return dados ? dados : ""; }
size_t StringSegura::tamanho() const { return tam; }

int main() {
    StringSegura a("ola");
    StringSegura vazia;                       // OK: construtor =default
    StringSegura b = move(a);                 // OK: construtor de movimento
    vazia = move(b);                          // OK: atribuição por movimento
    cout << "vazia = " << vazia.c_str() << " | a.tam = " << a.tamanho() << '\n';

    // StringSegura c = vazia;                // ERRO de compilação: cópia deletada
    // StringSegura d; d = vazia;             // ERRO de compilação: atribuição por cópia deletada
}
/* EXPLICAÇÃO
 - '= default' pede ao compilador a implementação padrão (aqui, do construtor padrão, com os
   inicializadores dos membros), deixando a intenção explícita.
 - '= delete' faz qualquer uso da função gerar erro de compilação (mais claro que deixar privada).
   Deletei também o construtor de cópia: com ponteiro cru, a cópia padrão seria rasa (double free).
 - Movimentação: "rouba" o ponteiro e deixa a origem em estado válido (nullptr), sem alocar nem
   copiar. Marcada noexcept para que contêineres a usem com segurança.
 - Não usei '= default' no movimento porque ele apenas copiaria o ponteiro, sem anular o original.
*/
