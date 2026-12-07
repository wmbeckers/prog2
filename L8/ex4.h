#pragma once

class Inteiro {
    int* p;
public:
    explicit Inteiro(int v);
    Inteiro(const Inteiro& o);                 // cópia PROFUNDA
    Inteiro& operator=(const Inteiro& o);
    ~Inteiro();
    void set(int v);
    int get() const;
    const int* endereco() const;
};
