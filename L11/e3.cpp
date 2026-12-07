#include <iostream>
#include <string>

class Produto {
private:
    int codigo;
    std::string descricao;
    double preco;

public:
    Produto(int codigo, const std::string& descricao, double preco)
        : codigo(codigo), descricao(descricao), preco(preco) {}

    friend void exibirProduto(const Produto& produto);
};

void exibirProduto(const Produto& produto) {
    std::cout << "Codigo: " << produto.codigo << "\nDescricao: "
              << produto.descricao << "\nPreco: R$ " << produto.preco << '\n';
}

int main() {
    Produto produto(42, "Caneta", 3.50);
    exibirProduto(produto);
    std::cout << "A funcao friend acessa os privados, mas amizade excessiva "
                 "aumenta o acoplamento e enfraquece o encapsulamento.\n";
}
