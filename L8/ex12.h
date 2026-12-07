#pragma once
#include <cstddef>

class Buffer {
    int* dados;
    std::size_t n;
public:
    explicit Buffer(std::size_t tamanho = 0, int valor = 0);
    ~Buffer();
    Buffer(const Buffer& o);                      // cópia profunda
    Buffer& operator=(const Buffer& o);
    Buffer(Buffer&& o) noexcept;                  // movimentação
    Buffer& operator=(Buffer&& o) noexcept;
    Buffer operator+(const Buffer& o) const;      // soma elemento a elemento
    int& operator[](std::size_t i);
    int operator[](std::size_t i) const;
    std::size_t tamanho() const;
    void imprimir(const char* nome) const;
};
