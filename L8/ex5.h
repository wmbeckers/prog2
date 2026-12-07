#pragma once
#include <fstream>
#include <string>

class ArquivoTexto {
    std::ofstream arq;
public:
    explicit ArquivoTexto(const std::string& caminho);
    ArquivoTexto(const ArquivoTexto&) = delete;              // recurso com dono único
    ArquivoTexto& operator=(const ArquivoTexto&) = delete;
    ~ArquivoTexto();
    bool aberto() const;
    void escrever(const std::string& s);
};
