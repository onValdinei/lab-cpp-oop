#include <iostream>
#include <string>
#include <stdexcept>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/prepared_statement.h>

using namespace std;

int main() {
    string nome, sobrenome, telefone, email;
    int idade;

    cout << "Digite seu nome: ";
    getline(cin, nome);

    cout << "Digite seu sobrenome: ";
    getline(cin, sobrenome);

    cout << "Digite sua idade: ";
    cin >> idade;
    cin.ignore();

    cout << "Digite seu telefone: ";
    getline(cin, telefone);

    cout << "Digite seu email: ";
    getline(cin, email);

    try {
        // Inicializa o driver
        sql::mysql::MySQL_Driver *driver;
        sql::Connection *con;
        sql::PreparedStatement *pstmt;

        driver = sql::mysql::get_mysql_driver_instance();
        con = driver->connect("tcp://127.0.0.1:3306", "root", "");

        // Seleciona o banco de dados
        con->setSchema("CPP");

        // Prepara a query de inserção
        pstmt = con->prepareStatement(
            "INSERT INTO contatos (nome, sobrenome, idade, telefone, email) VALUES (?, ?, ?, ?, ?)"
        );

        pstmt->setString(1, nome);
        pstmt->setString(2, sobrenome);
        pstmt->setInt(3, idade);
        pstmt->setString(4, telefone);
        pstmt->setString(5, email);

        pstmt->executeUpdate();

        cout << "\nDados inseridos com sucesso na tabela 'contatos'!" << endl;

        delete pstmt;
        delete con;
    } catch (sql::SQLException &e) {
        cerr << "Erro ao acessar o banco de dados: " << e.what() << endl;
    }

    return 0;
}
