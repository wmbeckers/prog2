#include <iostream>
#include <stdexcept>
#include <string>

class Produto {
private:
    int codigo;
    std::string descricao;
    double preco;

public:
    Produto(int codigo, const std::string& descricao, double preco)
        : codigo(codigo), descricao(descricao), preco(0.0) {
        setPreco(preco);
    }

    int getCodigo() const { return codigo; }
    const std::string& getDescricao() const { return descricao; }
    double getPreco() const { return preco; }

    void setPreco(double novoPreco) {
        if (novoPreco <= 0.0) {
            throw std::invalid_argument("O preco deve ser maior que zero.");
        }
        preco = novoPreco;
    }
};

int main() {
    try {
        Produto produto(101, "Caderno", 18.90);
        std::cout << produto.getCodigo() << " - " << produto.getDescricao()
                  << " - R$ " << produto.getPreco() << '\n';

        // produto.preco = 10.0; // Erro: preco e privado e nao pode ser acessado aqui.
        std::cout << "A alteracao direta de preco nao compila; use setPreco().\n";
        produto.setPreco(21.50);
        std::cout << "Preco atualizado: R$ " << produto.getPreco() << '\n';
    } catch (const std::invalid_argument& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }
}
