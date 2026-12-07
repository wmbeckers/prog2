#include <iostream>

namespace Cadastro {
void executar() {
    std::cout << "Funcao executar() do namespace Cadastro.\n";
}
}

namespace Relatorios {
void executar() {
    std::cout << "Funcao executar() do namespace Relatorios.\n";
}
}

int main() {
    Cadastro::executar();
    Relatorios::executar();

    {
        using Cadastro::executar;  // using declara um nome especifico.
        executar();
    }

    {
        using namespace Relatorios;  // using namespace abre os nomes do namespace.
        executar();
    }

    std::cout << "Use :: para qualificar o nome; using importa um nome, "
                 "enquanto using namespace disponibiliza todos os nomes "
                 "para busca neste escopo.\n";
}