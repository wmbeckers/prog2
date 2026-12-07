// Ex. 10 - Regras e boas práticas na sobrecarga
#include "ex10.h"
#include <iostream>
using namespace std;

Dinheiro Dinheiro::operator+(const Dinheiro& o) const { return {centavos + o.centavos}; }

// (e) Tecnicamente compilaria, mas é má prática:
// struct Banco { void operator+(int id) { /* exclui registro! */ } };

int main() {
    Dinheiro a{150}, b{275};
    cout << (a + b).centavos << " centavos\n";   // 425
}
/* ANÁLISE
 (a) Criar operador novo (ex.: **): NÃO permitido. Só se sobrecarregam operadores existentes;
     símbolos novos não são tokens válidos.
 (b) Alterar a precedência (ou associatividade, ou aridade) de +: NÃO permitido. A sobrecarga muda
     o significado, mas a gramática (precedência) continua a da linguagem. Use parênteses se preciso.
 (c) Sobrecarregar + para classe própria: PERMITIDO (exemplo acima).
 (d) Redefinir + entre dois int: NÃO permitido. Pelo menos um operando deve ser de tipo definido
     pelo usuário (classe/enum); operadores para tipos nativos não podem ser alterados.
 (e) Usar + para excluir registros: o compilador aceita (é só uma função), mas viola o PRINCÍPIO DA
     MENOR SURPRESA: quem lê 'banco + 5' espera soma/adição, não remoção. Riscos: bugs difíceis de
     achar, perda de dados em operação aparentemente inofensiva, código ilegível e difícil de manter.
     Boa prática: mantenha o operador coerente com seu significado usual; para ações sem equivalente
     natural, use um método com nome claro (remover(id)).
*/
