#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Notificacao {
public:
    virtual ~Notificacao() {}
    virtual void enviar() const = 0;
};

class Email : public Notificacao {
private:
    std::string destinatario;

public:
    explicit Email(const std::string& destinatario)
        : destinatario(destinatario) {}

    void enviar() const override {
        std::cout << "Enviando email para " << destinatario << ".\n";
    }
};

class SMS : public Notificacao {
private:
    std::string telefone;

public:
    explicit SMS(const std::string& telefone) : telefone(telefone) {}

    void enviar() const override {
        std::cout << "Enviando SMS para " << telefone << ".\n";
    }
};

class NotificacaoPush : public Notificacao {
private:
    std::string dispositivo;

public:
    explicit NotificacaoPush(const std::string& dispositivo)
        : dispositivo(dispositivo) {}

    void enviar() const override {
        std::cout << "Enviando notificacao push para " << dispositivo << ".\n";
    }
};

int main() {
    std::vector<std::unique_ptr<Notificacao>> notificacoes;
    notificacoes.push_back(
        std::unique_ptr<Notificacao>(new Email("ana@example.com")));
    notificacoes.push_back(
        std::unique_ptr<Notificacao>(new SMS("+5511999999999")));
    notificacoes.push_back(
        std::unique_ptr<Notificacao>(new NotificacaoPush("celular-Ana")));

    for (const std::unique_ptr<Notificacao>& notificacao : notificacoes) {
        notificacao->enviar();
    }

    std::cout << "A classe base define a abstracao; cada derivada implementa "
                 "enviar(). O polimorfismo permite adicionar novos canais "
                 "sem alterar este loop (Aberto/Fechado).\n";
}
