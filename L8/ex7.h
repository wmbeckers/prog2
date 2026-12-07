#pragma once

struct TagTriangulo {};                       // tipo "etiqueta" para diferenciar a assinatura
inline constexpr TagTriangulo triangulo{};

double calcularArea(double lado);                                  // quadrado
double calcularArea(double largura, double altura);                // retângulo
double calcularArea(TagTriangulo, double base, double altura);     // triângulo
