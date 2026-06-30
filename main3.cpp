// MAIN3.CPP:  Criando o objeto na HEAP
// O código  cria a classe Pessoa, demonstra o uso da instancia com Setters e toString(), e por fim limpa AUTOMATICAMENTE o objeto  da memória

#include <iostream>
#include <string>
#include <regex>
#include <limits>      // necessário para usar std::numeric_limits
#include <memory> // necessário para usar std::unique_ptr e std::make_unique, para limpeza automática da memória

class Pessoa {
private:
    std::string nome;
    std::string sobrenome;
    int idade;
    std::string telefone;
    std::string email;

    // Método auxiliar para validar o e-mail
    bool isEmailValido(const std::string& email) {
        const std::regex padrao(
            R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)"
        );
        return std::regex_match(email, padrao);
    }

public:
    // Construtor
    Pessoa(std::string nome, std::string sobrenome, int idade, 
           std::string telefone, std::string email) {
        this->nome = nome;
        this->sobrenome = sobrenome;
        this->idade = idade;
        this->telefone = telefone;
        setEmail(email); // usa o setter para validar já na criação
    }

    // Destrutor (chamado automaticamente quando o unique_ptr libera o objeto)
    ~Pessoa() {
        std::cout << "Destrutor chamado para: " << nome << " " << sobrenome << std::endl;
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
        if (isEmailValido(email)) {
            this->email = email;
        } else {
            std::cerr << "E-mail invalido: " << email 
                      << ". Mantendo valor anterior.\n";
        }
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
    
    // Criação do objeto com unique_ptr (memória liberada automaticamente)
    // O make_unique cria o objeto no heap e o unique_ptr toma posse dele.
    // O unique_ptr chama o destrutor e libera a memória automaticamente quando p1 sai de escopo (no final da main).
    // std::unique_ptr<Pessoa> p1 = std::make_unique<Pessoa>(...): substitui o new Pessoa(...).

    std::unique_ptr<Pessoa> p1 = std::make_unique<Pessoa>(
        "João", "Silva", 30, "(99) 99999-9999", "joao.silva@email.com"
    );
    std::cout << p1->toString() << std::endl;


    // Tentando definir um e-mail inválido
    p1->setEmail("email-invalido");
    std::cout << p1->toString() << std::endl;


    // Definindo um e-mail válido
    p1->setEmail("joao.novo@dominio.com.br");
    std::cout << p1->toString() << std::endl;

    // Não é necessário "delete" — o unique_ptr libera a memória
    // automaticamente quando sai de escopo (ao final da main)

    // Pausa antes de finalizar o programa
    std::cout << "\nPressione ENTER para sair...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();

    return 0;
}