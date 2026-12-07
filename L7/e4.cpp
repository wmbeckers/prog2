#include <iostream>
#include <string>

class Livro {
private:
    std::string titulo;
    std::string autor;
    int numeroPaginas;

public:
    Livro(const std::string& titulo, const std::string& autor, int paginas)
        : titulo(titulo), autor(autor), numeroPaginas(paginas) {}

    const std::string& getTitulo() const { return titulo; }
    const std::string& getAutor() const { return autor; }
    int getNumeroPaginas() const { return numeroPaginas; }

    void setTitulo(const std::string& novoTitulo) { titulo = novoTitulo; }
    void setAutor(const std::string& novoAutor) { autor = novoAutor; }
    void setNumeroPaginas(int paginas) { numeroPaginas = paginas; }
};

int main() {
    Livro livros[] = {
        Livro("Dom Casmurro", "Machado de Assis", 256),
        Livro("O Hobbit", "J. R. R. Tolkien", 310),
        Livro("A Hora da Estrela", "Clarice Lispector", 88)
    };

    for (const Livro& livro : livros) {
        std::cout << livro.getTitulo() << " - " << livro.getAutor() << " ("
                  << livro.getNumeroPaginas() << " paginas)\n";
    }
}
