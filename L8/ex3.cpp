// Ex. 3 - Lista de inicialização de membros
#include "ex3.h"
#include <iostream>
using namespace std;

Produto::Produto(int c, const string& n, double p) : codigo(c), nome(n), preco(p) {}
// Produto::Produto(int c, ...) { codigo = c; }   // ERRO: não se pode atribuir a const

void Produto::exibir() const { cout << codigo << " - " << nome << " - R$ " << preco << '\n'; }

int main() {
    Produto p(101, "Caderno", 19.9);
    p.exibir();
}
/* EXPLICAÇÃO
 - Membros const (e referências) precisam ser INICIALIZADOS no momento da criação; no corpo do
   construtor eles já existem, então 'codigo = c;' seria uma atribuição, proibida para const.
   Só a lista de inicialização constrói o membro já com o valor.
 - Comparação: na lista, cada membro é construído diretamente com o valor. No corpo, o membro é
   primeiro construído por padrão e depois atribuído (duas operações). Para std::string isso
   significa construir vazia e depois copiar: menos eficiente. Membros sem construtor padrão
   também só podem ser inicializados pela lista.
 - A ordem de inicialização segue a ordem de declaração na classe, não a ordem da lista.
*/
