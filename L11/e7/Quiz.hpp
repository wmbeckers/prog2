#ifndef QUIZ_HPP
#define QUIZ_HPP

#include <iosfwd>
#include <stdexcept>
#include <string>

namespace JogoPerguntas {

class EntradaInvalida : public std::runtime_error {
public:
    explicit EntradaInvalida(const std::string& mensagem);
};

void executar(std::istream& entrada, std::ostream& saida);

}  // namespace JogoPerguntas

#endif
