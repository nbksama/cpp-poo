#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

class Produto {
   private:
    int ID, Quantidade; string Nome; double Preco;

   public:
    Produto(int iD, double preco, int quantidade, string nome) : ID(iD), Preco(preco), Quantidade(quantidade), Nome(nome) {}

    int getID() const { return ID; }
    string getNome() const { return Nome; }
    double getPreco() const { return Preco; }
    int getQtd() const { return Quantidade; }
};

class Venda {
   private:
    int IDvenda; double ValorVenda;
    vector<int> IDprodVendidos;

   public:
    Venda(int idVenda, const vector<int>& ids, double total): IDvenda(idVenda), IDprodVendidos(ids), ValorVenda(total) {}

    int getValor() const { return ValorVenda; }
    int getIDvenda() const { return IDvenda; }
    vector<int> getIDprods() const { return IDprodVendidos; }
};

class GerenciardorLoja {
   private:
    vector<Venda> vendas;
    map<int, Produto> estoque;

   public:
    void adicionarProduto(int id, const string& nome, double preco, int qtd) {
        if (estoque.count(id)) {
            cout << "Erro: produto com ID " << id << " ja existe.\n";
            return;
        }
        estoque.emplace(id, Produto(id, preco, qtd, nome));
        cout << "Produto \"" << nome << "\" adicionado com sucesso.\n";
    }

    void realizarVenda(int idProd, int qtd) {
        auto busca = estoque.find(idProd);
        if (busca == estoque.end()) {
            cout << "Erro: produto ID: " << idProd << " nao encontrado" << endl;
            return;
        } else {
            Produto& p = busca->second;

            if (qtd > p.getQtd()) {
                cout << "Erro: estoque insuficiente para \"" << p.getNome() << "\". Disponivel: " << p.getQtd() << "\n";
                return;
            } else {
                double total = qtd * p.getPreco();
                p = Produto(p.getID(), p.getPreco(), p.getQtd() - qtd, p.getNome());

                vendas.emplace_back(vendas.size() + 1, vector<int>{idProd}, total);
                cout << "Venda realizada: " << qtd << " unidade(s) de \"" << p.getNome() << "\" por R$ " << total << "\n";
            }
        }
    }

    void exibirEstoqueBaixo() const {
        cout << "Produtos com estoque baixo (quantidade < 5):\n";
        for (const auto& par : estoque) {
            const Produto& p = par.second;
            if (p.getQtd() < 5) {
                cout << "ID: " << p.getID() << ", Nome: " << p.getNome() << ", Quantidade: " << p.getQtd() << "\n";
            }
        }
    }
};

int main(){
    int opcao;
    GerenciardorLoja loja;
    do {
        cout << "\nMenu:\n1. Adicionar Produto\n2. Realizar Venda\n3. Exibir Estoque Baixo\n0. Sair\nEscolha uma opcao: "; cin >> opcao;

        switch (opcao) {
            case 1: {
                int id, qtd; double preco; string nome;
                cout << "Digite o ID do produto: "; cin >> id;
                cout << "Digite o nome do produto: "; cin.ignore(); getline(cin, nome);
                cout << "Digite o preco do produto: "; cin >> preco;
                cout << "Digite a quantidade do produto: "; cin >> qtd;
                loja.adicionarProduto(id, nome, preco, qtd);
                break;
            }
            case 2: {
                int idProd, qtd;
                cout << "Digite o ID do produto para venda: "; cin >> idProd;
                cout << "Digite a quantidade para venda: "; cin >> qtd;
                loja.realizarVenda(idProd, qtd);
                break;
            }
            case 3:
                loja.exibirEstoqueBaixo();
                break;
            case 0:
                cout << "Encerrando o programa.\n";
                break;
            default:
                cout << "Opcao invalida. Tente novamente.\n";
        }
    } while (opcao != 0);
}