#include "Quiz.hpp"

#include <iostream>
#include <sstream>
#include <string>

namespace JogoPerguntas {

EntradaInvalida::EntradaInvalida(const std::string& mensagem)
    : std::runtime_error(mensagem) {}

namespace {

struct Pergunta {
    const char* texto;
    const char* opcao1;
    const char* opcao2;
    const char* opcao3;
    int respostaCorreta;
};

int lerResposta(std::istream& entrada) {
    std::string linha;
    if (!std::getline(entrada, linha)) {
        throw EntradaInvalida("A entrada foi encerrada antes da resposta.");
    }

    std::istringstream conversor(linha);
    int resposta;
    char caractereExtra;
    if (!(conversor >> resposta) || (conversor >> caractereExtra)) {
        throw EntradaInvalida("Digite somente o numero de uma opcao.");
    }
    if (resposta < 1 || resposta > 3) {
        throw EntradaInvalida("A opcao deve ser 1, 2 ou 3.");
    }
    return resposta;
}

}  // namespace

void executar(std::istream& entrada, std::ostream& saida) {
    const Pergunta perguntas[] = {
        {"Qual linguagem estamos usando?", "C++", "HTML", "SQL", 1},
        {"Qual palavra-chave define uma funcao virtual pura?",
         "static", "virtual", "friend", 2},
        {"Qual estrutura permite tratar uma excecao?",
         "try/catch", "if/else", "for/while", 1}
    };

    int pontos = 0;
    const int quantidade = sizeof(perguntas) / sizeof(perguntas[0]);
    saida << "I want to play a game - Quiz de C++\n";

    for (int i = 0; i < quantidade; ++i) {
        const Pergunta& pergunta = perguntas[i];
        saida << "\n" << (i + 1) << ". " << pergunta.texto << "\n"
              << "1) " << pergunta.opcao1 << "\n"
              << "2) " << pergunta.opcao2 << "\n"
              << "3) " << pergunta.opcao3 << "\n"
              << "Resposta: ";

        const int resposta = lerResposta(entrada);
        if (resposta == pergunta.respostaCorreta) {
            ++pontos;
            saida << "Correto!\n";
        } else {
            saida << "Resposta incorreta.\n";
        }
    }

    saida << "\nFim do jogo! Pontuacao: " << pontos << "/" << quantidade
          << ".\n";
}

}  // namespace JogoPerguntas
