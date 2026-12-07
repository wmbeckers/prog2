#pragma once

// (c) Permitido e correto: + entre objetos de uma classe própria
struct Dinheiro {
    long centavos;
    Dinheiro operator+(const Dinheiro& o) const;
};
