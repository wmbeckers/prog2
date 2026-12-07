#pragma once
#include <cstddef>

class StringSegura {
    char* dados = nullptr;
    std::size_t tam = 0;
public:
    StringSegura() = default;                               // gerado pelo compilador
    explicit StringSegura(const char* s);
    ~StringSegura();

    StringSegura(const StringSegura&) = delete;             // proíbe cópia
    StringSegura& operator=(const StringSegura&) = delete;  // proíbe atribuição por cópia

    StringSegura(StringSegura&& o) noexcept;                // movimentação
    StringSegura& operator=(StringSegura&& o) noexcept;

    const char* c_str() const;
    std::size_t tamanho() const;
};
