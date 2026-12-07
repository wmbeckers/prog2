// Ex. 12 - Desafio integrador: classe Buffer
#include "ex12.h"
#include <iostream>
#include <stdexcept>
#include <utility>
using namespace std;

Buffer::Buffer(size_t tamanho, int valor) : dados(tamanho ? new int[tamanho] : nullptr), n(tamanho) {
    for (size_t i = 0; i < n; ++i) dados[i] = valor;
}

Buffer::~Buffer() { delete[] dados; }

Buffer::Buffer(const Buffer& o) : dados(o.n ? new int[o.n] : nullptr), n(o.n) {
    for (size_t i = 0; i < n; ++i) dados[i] = o.dados[i];
}

Buffer& Buffer::operator=(const Buffer& o) {
    if (this != &o) { Buffer tmp(o); swap(dados, tmp.dados); swap(n, tmp.n); }
    return *this;
}

Buffer::Buffer(Buffer&& o) noexcept : dados(o.dados), n(o.n) { o.dados = nullptr; o.n = 0; }

Buffer& Buffer::operator=(Buffer&& o) noexcept {
    if (this != &o) { delete[] dados; dados = o.dados; n = o.n; o.dados = nullptr; o.n = 0; }
    return *this;
}

Buffer Buffer::operator+(const Buffer& o) const {
    if (n != o.n) throw invalid_argument("Buffers de tamanhos diferentes");
    Buffer r(n);
    for (size_t i = 0; i < n; ++i) r.dados[i] = dados[i] + o.dados[i];
    return r;                              // movido/elidido, sem cópia
}

int& Buffer::operator[](size_t i) { return dados[i]; }
int Buffer::operator[](size_t i) const { return dados[i]; }
size_t Buffer::tamanho() const { return n; }

void Buffer::imprimir(const char* nome) const {
    cout << nome << ": ";
    for (size_t i = 0; i < n; ++i) cout << dados[i] << ' ';
    cout << '\n';
}

int main() {
    Buffer a(4, 1), b(4, 2);
    for (size_t i = 0; i < 4; ++i) b[i] += i;
    Buffer c = a + b;                // soma elemento a elemento
    c.imprimir("a+b");

    Buffer d = c;                    // cópia profunda
    d[0] = 100;
    c.imprimir("c (inalterado)"); d.imprimir("d (copia)");

    Buffer e = move(d);              // movimentação
    cout << "d.tamanho apos move = " << d.tamanho() << '\n';
    e.imprimir("e");

    try { Buffer x(3), y(5); Buffer z = x + y; }
    catch (const invalid_argument& ex) { cout << "Erro: " << ex.what() << '\n'; }
}
/* EXPLICAÇÃO
 - Construtor parametrizado: aloca o vetor no heap e inicializa os valores.
 - Destrutor: delete[] libera a memória (evita vazamento).
 - Construtor de cópia / atribuição por cópia: cópia profunda, cada Buffer tem seu bloco (evita
   compartilhamento e double free). A atribuição usa copy-and-swap (segura contra auto-atribuição).
 - Construtor/atribuição de movimentação: transfere o ponteiro e anula a origem, sem alocação nem
   cópia: eficiente (ex.: retorno de operator+ ou std::move).
 - operator+: devolve novo Buffer; se os tamanhos diferem, lança std::invalid_argument em vez de
   acessar memória fora dos limites. Outra opção seria retornar um Buffer vazio ou o tamanho mínimo.
*/
