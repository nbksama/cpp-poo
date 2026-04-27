#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

class Livro {
private:
    int ID;
    string Nome; string Genero; string Ano; string Autor;
    bool emprestado;

public:
    Livro(int id, string nome, string genero, string ano, string autor) : ID(id), Nome(nome), Genero(genero), Ano(ano), Autor(autor), emprestado(false) {}

    int getId() const {
        return ID;
    }

    string getNome() const {
        return Nome;
    }

    string getInfo() const {
        return "ID: " + to_string(ID) + " | Nome: " + Nome + " | Genero: " + Genero + " | Ano: " + Ano + " | Autor: " + Autor;
    }

    bool Emprestado() const {
        return emprestado;
    }

    void setEmprestado(bool status) {
        emprestado = status;
    }
};

class Leitor {
private:
    int ID;
    string Nome;
    string Cpf;
    vector<int> livrosEmprestados; 

public:
    Leitor(int id, string nome, string cpf) : ID(id), Nome(nome), Cpf(cpf) {}

    int getId() const {
        return ID;
    }

    string getNome() const {
        return Nome;
    }

    string getDados() const {
        return "ID: " + to_string(ID) + " | Nome: " + Nome + " | CPF: " + Cpf;
    }

    void adicionarLivroEmprestado(int livroId) {
        livrosEmprestados.push_back(livroId);
    }

    void removerLivroEmprestado(int livroId) {
        auto busca = find(livrosEmprestados.begin(), livrosEmprestados.end(), livroId);
        if (busca != livrosEmprestados.end()) {
            livrosEmprestados.erase(busca);
        }
    }

    vector<int> getLivrosEmprestados() const {
        return livrosEmprestados;
    }

    void exibirLivrosEmprestados() const {
        if (livrosEmprestados.empty()) {
            cout << "Nenhum livro emprestado." << endl;
        } else {
            cout << "Livros emprestados (IDs): ";
            for (int id : livrosEmprestados) {
                cout << id << " ";
            }
            cout << endl;
        }
    }
};

class Biblioteca {
private:
    vector<Livro> livros;
    vector<Leitor> leitores;

public:
    void adicionarLivro(const Livro& livro) {
        auto busca = find_if(livros.begin(), livros.end(), [&livro](const Livro& l) { return l.getId() == livro.getId(); });
        
        if (busca != livros.end()) {
            cout << "Erro: Ja existe um livro com o ID " << livro.getId() << endl;
            return;
        }
        
        livros.push_back(livro);
        cout << "Livro registrado com sucesso!" << endl;
        cout << livro.getInfo() << endl;
    }

    void adicionarLeitor(const Leitor& leitor) {
        auto busca = find_if(leitores.begin(), leitores.end(), [&leitor](const Leitor& l) { return l.getId() == leitor.getId(); });
        
        if (busca != leitores.end()) {
            cout << "Erro: Ja existe um leitor com o ID " << leitor.getId() << endl;
            return;
        }
        
        leitores.push_back(leitor);
        cout << "Leitor registrado com sucesso!" << endl;
        cout << leitor.getDados() << endl;
    }

    void emprestarLivro(int livroId, int leitorId) {
        auto livroBusca = find_if(livros.begin(), livros.end(), [livroId](const Livro& l) { return l.getId() == livroId; });
        
        if (livroBusca == livros.end()) {
            cout << "Erro: Livro com ID " << livroId << " nao encontrado!" << endl;
            return;
        }
        
        if (livroBusca->Emprestado()) {
            cout << "Erro: Livro \"" << livroBusca->getNome() << "\" ja esta emprestado!" << endl;
            return;
        }
        
        auto leitorBusca = find_if(leitores.begin(), leitores.end(), [leitorId](const Leitor& l) { return l.getId() == leitorId; });
        
        if (leitorBusca == leitores.end()) {
            cout << "Erro: Leitor com ID " << leitorId << " nao encontrado!" << endl;
            return;
        }
        
        livroBusca->setEmprestado(true);
        leitorBusca->adicionarLivroEmprestado(livroId);
        
        cout << "\n EMPRESTIMO REALIZADO COM SUCESSO " << "Livro: " << livroBusca->getInfo() << "Leitor: " << leitorBusca->getDados() << endl;
    }

    void devolverLivro(int livroId, int leitorId) {
        auto livroBusca = find_if(livros.begin(), livros.end(), [livroId](const Livro& l) { return l.getId() == livroId; });
        
        if (livroBusca == livros.end()) {
            cout << "Erro: Livro com ID " << livroId << " nao encontrado!" << endl;
            return;
        }
        
        if (!livroBusca->Emprestado()) {
            cout << "Erro: Livro \"" << livroBusca->getNome() << "\" nao estava emprestado!" << endl;
            return;
        }
        
        auto leitorBusca = find_if(leitores.begin(), leitores.end(), [leitorId](const Leitor& l) { return l.getId() == leitorId; });
        
        if (leitorBusca == leitores.end()) {
            cout << "Erro: Leitor com ID " << leitorId << " nao encontrado!" << endl;
            return;
        }
        
        vector<int> livrosLeitor = leitorBusca->getLivrosEmprestados();
        if (find(livrosLeitor.begin(), livrosLeitor.end(), livroId) == livrosLeitor.end()) {
            cout << "Erro: Este leitor nao pegou este livro emprestado!" << endl;
            return;
        }
        
        livroBusca->setEmprestado(false);
        leitorBusca->removerLivroEmprestado(livroId);
        
        cout << "\nDEVOLUCAO REALIZADA COM SUCESSO " << "Livro: " << livroBusca->getInfo() << "Leitor: " << leitorBusca->getDados() << endl;
    }

    void exibirLivrosDisponiveis() const {
        cout << "\n LIVROS DISPONIVEIS PARA EMPRESTIMO " << endl;
        bool temDisponivel = false;
        
        for (const auto& livro : livros) {
            if (!livro.Emprestado()) {
                cout << "  - " << livro.getInfo() << endl;
                temDisponivel = true;
            }
        }
        
        if (!temDisponivel) {
            cout << "Nenhum livro disponivel no momento." << endl;
        }
    }

    void exibirLivrosEmprestados() const {
        cout << "\n LIVROS EMPRESTADOS" << endl;
        bool temEmprestado = false;
        
        for (const auto& livro : livros) {
            if (livro.Emprestado()) {
                cout << "  - " << livro.getInfo() << endl;
                temEmprestado = true;
            }
        }
        
        if (!temEmprestado) {
            cout << "Nenhum livro emprestado no momento." << endl;
        }
    }

    void exibirTodosLivros() const {
        cout << "\nTODOS OS LIVROS " << endl;
        if (livros.empty()) {
            cout << "Nenhum livro cadastrado." << endl;
        } else {
            for (const auto& livro : livros) {
                cout << "  - " << livro.getInfo();
                if (livro.Emprestado()) {
                    cout << " [EMPRESTADO]";
                } else {
                    cout << " [DISPONIVEL]";
                }
                cout << endl;
            }
        }
    }

    void exibirTodosLeitores() const {
        cout << "\n TODOS OS LEITORES" << endl;
        if (leitores.empty()) {
            cout << "Nenhum leitor cadastrado." << endl;
        } else {
            for (const auto& leitor : leitores) {
                cout << "  - " << leitor.getDados() << endl;
            }
        }
    }

    void exibirLivrosPorLeitor(int leitorId) const {
        auto leitorBusca = find_if(leitores.begin(), leitores.end(), [leitorId](const Leitor& l) { return l.getId() == leitorId; });
        
        if (leitorBusca == leitores.end()) {
            cout << "Leitor nao encontrado!" << endl;
            return;
        }
        
        cout << "\n LIVROS EMPRESTADOS PARA " << leitorBusca->getNome() << " " << endl;
        vector<int> livrosIds = leitorBusca->getLivrosEmprestados();
        
        if (livrosIds.empty()) {
            cout << "Este leitor nao possui livros emprestados." << endl;
        } else {
            for (int id : livrosIds) {
                auto livroBusca = find_if(livros.begin(), livros.end(),
                    [id](const Livro& l) { return l.getId() == id; });
                if (livroBusca != livros.end()) {
                    cout << "  - " << livroBusca->getInfo() << endl;
                }
            }
        }
    }
};

int main() {
    Biblioteca biblioteca;
    int opcao, id, leitorId, livroId;
    string nome, genero, autor, cpf, ano;
    
    do {
        cout << "1. Adicionar livro" << "\n2. Adicionar leitor" << "\n3. Emprestar livro" << "\n4. Devolver livro" << "\n5. Exibir livros disponiveis" << "\n6. Exibir livros emprestados" << "\n7. Exibir todos os livros" << "\n8. Exibir todos os leitores" << "\n9. Exibir livros por leitor" << "\n0. Sair" << endl;
        cout << "Escolha uma opcao: "; cin >> opcao; cin.ignore();
        
        switch(opcao) {
            case 1: {
                
                cout << "Digite o ID do livro: "; cin >> id; cin.ignore();
                cout << "Digite o nome do livro: "; getline(cin, nome);
                cout << "Digite o genero: "; getline(cin, genero);
                cout << "Digite o ano: "; getline(cin, ano);
                cout << "Digite o autor: "; getline(cin, autor);
                
                Livro novoLivro(id, nome, genero, ano, autor);
                biblioteca.adicionarLivro(novoLivro);
                break;
            }
            case 2: {
               
                cout << "Digite o ID do leitor: "; cin >> id; cin.ignore();
                cout << "Digite o nome do leitor: "; getline(cin, nome);
                cout << "Digite o CPF do leitor: "; getline(cin, cpf);
                
                Leitor novoLeitor(id, nome, cpf);
                biblioteca.adicionarLeitor(novoLeitor);
                break;
            }
            case 3: {
                
                cout << "Digite o ID do livro: "; cin >> livroId;
                cout << "Digite o ID do leitor: "; cin >> leitorId;
                
                biblioteca.emprestarLivro(livroId, leitorId);
                break;
            }
            case 4: {
                
                cout << "Digite o ID do livro: "; cin >> livroId;
                cout << "Digite o ID do leitor: "; cin >> leitorId;
                
                biblioteca.devolverLivro(livroId, leitorId);
                break;
            }
            case 5:
                biblioteca.exibirLivrosDisponiveis();
                break;
            case 6:
                biblioteca.exibirLivrosEmprestados();
                break;
            case 7:
                biblioteca.exibirTodosLivros();
                break;
            case 8:
                biblioteca.exibirTodosLeitores();
                break;
            case 9: {
                
                cout << "Digite o ID do leitor: "; cin >> leitorId;
                biblioteca.exibirLivrosPorLeitor(leitorId);
                break;
            }
            case 0:
                cout << "\nEncerrando o sistema" << endl;
                break;
            default:
                cout << "Opcao invalida! Tente novamente" << endl;
        }
    } while(opcao != 0);
    
    return 0;
}