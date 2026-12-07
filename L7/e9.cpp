#include <iostream>

int main() {
    std::cout << "Pessoa.h declara a interface da classe e seus prototipos.\n"
              << "main.cpp inclui Pessoa.h para conhecer a declaracao de Pessoa.\n"
              << "O linker combina os arquivos-objeto e resolve as definicoes "
                 "usadas entre eles.\n\n"
              << "Comando para compilar o exercicio 8:\n"
              << "g++ -std=c++11 main.cpp Pessoa.cpp -o cadastro\n";
}
