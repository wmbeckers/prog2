#pragma once

class Vetor3D {
    double x, y, z;
public:
    Vetor3D(double x = 0, double y = 0, double z = 0);
    Vetor3D operator+(const Vetor3D& o) const;   // soma de vetores
    double operator*(const Vetor3D& o) const;    // produto escalar
    void imprimir() const;
};
