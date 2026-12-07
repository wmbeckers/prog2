#include <iostream>
#include <string>

namespace SemHerancaVirtual {

class Dispositivo {
public:
    std::string identificador;

    explicit Dispositivo(const std::string& id) : identificador(id) {}

    void exibirIdentificador() const {
        std::cout << "Identificador: " << identificador << '\n';
    }
};

class Impressora : public Dispositivo {
public:
    Impressora() : Dispositivo("impressora") {}
};

class Scanner : public Dispositivo {
public:
    Scanner() : Dispositivo("scanner") {}
};

class Multifuncional : public Impressora, public Scanner {};

}  // namespace SemHerancaVirtual

namespace ComHerancaVirtual {

class Dispositivo {
public:
    std::string identificador;

    explicit Dispositivo(const std::string& id) : identificador(id) {}

    void exibirIdentificador() const {
        std::cout << "Identificador: " << identificador << '\n';
    }
};

class Impressora : virtual public Dispositivo {
public:
    Impressora() : Dispositivo("multifuncional") {}
};

class Scanner : virtual public Dispositivo {
public:
    Scanner() : Dispositivo("multifuncional") {}
};

class Multifuncional : public Impressora, public Scanner {
public:
    Multifuncional() : Dispositivo("MF-100"), Impressora(), Scanner() {}
};

}  // namespace ComHerancaVirtual

int main() {
    SemHerancaVirtual::Multifuncional duplicado;
    duplicado.SemHerancaVirtual::Impressora::exibirIdentificador();
    duplicado.SemHerancaVirtual::Scanner::exibirIdentificador();
    // duplicado.identificador; // Erro: existem duas subpartes Dispositivo.

    ComHerancaVirtual::Multifuncional compartilhado;
    compartilhado.exibirIdentificador();
    std::cout << "A heranca virtual compartilha uma unica subparte "
                 "Dispositivo e elimina a ambiguidade do diamante.\n";
}
