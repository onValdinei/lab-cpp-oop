// MAIN1.CPP:  Criando o objeto na pilha STACK
// O código cria a classe Pessoa, demonstra o uso da instancia com Setters e toString(), e por fim limpa AUTOMATICAMENTE o objeto  da memória
// Na classe atual, como usamos std::string (que gerencia sua própria memória automaticamente) e o objeto Pessoa foi criado na pilha (stack), o C++
//  já libera essa memória automaticamente quando o objeto sai de escopo — não há vazamento de memória para corrigir.

#include <iostream>
#include <string>

class Pessoa {
private:
    std::string nome;
    std::string sobrenome;
    int idade;
    std::string telefone;
    std::string email;

public:
    // Construtor
    Pessoa(std::string nome, std::string sobrenome, int idade, 
           std::string telefone, std::string email) {
        this->nome = nome;
        this->sobrenome = sobrenome;
        this->idade = idade;
        this->telefone = telefone;
        this->email = email;
    }

    // Getters
    std::string getNome() const {
        return nome;
    }

    std::string getSobrenome() const {
        return sobrenome;
    }

    int getIdade() const {
        return idade;
    }

    std::string getTelefone() const {
        return telefone;
    }

    std::string getEmail() const {
        return email;
    }

    // Setters
    void setNome(std::string nome) {
        this->nome = nome;
    }

    void setSobrenome(std::string sobrenome) {
        this->sobrenome = sobrenome;
    }

    void setIdade(int idade) {
        if (idade >= 0) {
            this->idade = idade;
        }
    }

    void setTelefone(std::string telefone) {
        this->telefone = telefone;
    }

    void setEmail(std::string email) {
        this->email = email;
    }

    // Método toString()
    std::string toString() const {
        return "Pessoa { Nome: " + nome + ", Sobrenome: " + sobrenome +
               ", Idade: " + std::to_string(idade) +
               ", Telefone: " + telefone +
               ", E-mail: " + email + " }";
    }
};

// Exemplo de uso
int main() {
    Pessoa p1("João", "Silva", 30, "(99) 99999-9999", "joao.silva@email.com");

    std::cout << p1.toString() << std::endl;

    // Usando setters
    p1.setIdade(31);
    p1.setTelefone("(99) 98888-8888");

    std::cout << p1.toString() << std::endl;

    return 0;
}