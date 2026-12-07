// Ex. 5 - Destrutor e RAII
#include "ex5.h"
#include <iostream>
using namespace std;

ArquivoTexto::ArquivoTexto(const string& caminho) : arq(caminho) {
    if (!arq.is_open()) cerr << "Erro: nao foi possivel abrir '" << caminho << "'\n";
    else cout << "Arquivo aberto: " << caminho << '\n';
}

ArquivoTexto::~ArquivoTexto() {
    if (arq.is_open()) { arq.close(); cout << "Arquivo fechado pelo destrutor\n"; }
}

bool ArquivoTexto::aberto() const { return arq.is_open(); }
void ArquivoTexto::escrever(const string& s) { if (arq.is_open()) arq << s << '\n'; }

int main() {
    {
        ArquivoTexto f("saida.txt");
        f.escrever("Ola, RAII!");
        cout << "Dentro do bloco\n";
    }   // <- f sai de escopo: destrutor roda aqui
    cout << "Fora do bloco\n";
    ArquivoTexto ruim("/pasta/inexistente/x.txt");   // demonstra falha de abertura
}
/* EXPLICAÇÃO
 RAII (Resource Acquisition Is Initialization): o recurso é adquirido no construtor (abrir o
 arquivo) e liberado no destrutor (fechar). O tempo de vida do recurso fica preso ao do objeto,
 então ele é fechado ao sair do escopo, mesmo com return antecipado ou exceção. Não é preciso
 lembrar de chamar close().
*/
