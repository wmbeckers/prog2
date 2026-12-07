#include <iostream>

class Recurso {
public:
    virtual ~Recurso() {
        std::cout << "Destrutor de Recurso.\n";
    }
};

class RecursoArquivo : public Recurso {
private:
    int* recurso;

public:
    RecursoArquivo() : recurso(new int(1)) {
        std::cout << "Recurso adicional adquirido.\n";
    }

    ~RecursoArquivo() override {
        delete recurso;
        std::cout << "Recurso adicional liberado.\n";
    }
};

int main() {
    Recurso* recurso = new RecursoArquivo();
    delete recurso;
    std::cout << "Com destrutor virtual, o destrutor derivado e chamado "
                 "antes do destrutor base.\n";
    std::cout << "Sem virtual, excluir por um ponteiro base pode nao executar "
                 "o destrutor derivado (comportamento indefinido), deixando "
                 "recursos sem liberacao.\n";
}
