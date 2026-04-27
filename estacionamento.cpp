#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Veiculo {
   private:
    string Placa, Marca, Ano;

   public:
    Veiculo(string placa, string marca, string ano) : Marca(marca), Ano(ano), Placa(placa) {}

    string getPlaca() const{
        return Placa;
    }

    string getDados() const {
        return "Marca: " + Marca + " | Placa: " + Placa + " | Ano: " + Ano;
    }

    void exibirDados() const { cout << getDados(); }
};

class Registros{
   private:
    Veiculo veiculo;
    string HorarioEntrada;
    string HorarioSaida;
    bool Ativo;

   public:
    Registros(const Veiculo& veiculo, const string& horarioEntrada) : veiculo(veiculo), HorarioEntrada(horarioEntrada), Ativo(true){}

    void registrarSaida(const string& horarioSaida){
        HorarioSaida = horarioSaida;
        Ativo = false;
        veiculo.exibirDados();
        cout << "entrada: " << HorarioEntrada << " saida: " << horarioSaida << endl;
    }
    string getPlaca() const{
        return veiculo.getPlaca();
    }
    Veiculo getVeiculo() const{
         return veiculo;  
    }
    string getHorarioEntrada() const{
        return HorarioEntrada;
    }
    string getHorarioSaida() const{
        return HorarioSaida;
    }
    bool ativo() const{
        return Ativo;
    }

    void exibirRegistrosAtivos() const{
        cout << veiculo.getDados();
        cout << " Entrada: " << HorarioEntrada << "| saida: ainda no estacionamento" << endl;
    }

    void exibirRegistrocompleto() const{
        cout << veiculo.getDados();
        cout << " Entrada: " << HorarioEntrada << "| saida: " << HorarioSaida <<endl;
    }
};

class Estacionamento {
    private:
     vector <Registros> registrosAtivos;
     vector <Registros> registrosSaidos;

    public:
        void registrarEntrada(const Veiculo& veiculo, const string& horarioEntrada){
            Registros registro(veiculo, horarioEntrada);
            registrosAtivos.push_back(registro);
            cout << "veiculo registrado" << endl;
            veiculo.exibirDados();
            cout << " horario: " << horarioEntrada << endl; 
        }

        void registrarSaida(const string& placa, const string& HorarioSaida){
            auto busca = find_if(registrosAtivos.begin(), registrosAtivos.end(), [&placa](const Registros& registro){return registro.getPlaca() == placa; } );
            if(busca != registrosAtivos.end()){
                busca->registrarSaida(HorarioSaida);
                registrosSaidos.push_back(*busca);
                registrosAtivos.erase(busca);
            cout << "veiculo com placa " << placa << " registrado na saida as " << HorarioSaida << endl;
            }else {
                cout << "veiculo com placa "<< placa << " nao encontrado no estacionamento" << endl;  
            }
        }
        void exibitVeiculosAtivos() const{
            cout << "veiculos atualmente no estacionamento" << endl;
            if(registrosAtivos.empty()){
                cout << "nenhum veiculo no estacionamento" << endl; return;
            }
            for(const auto& registro : registrosAtivos){
                cout<< "  - ";
                registro.exibirRegistrosAtivos();
            }
        }

        void gerarRelatorio() const{
            cout << "relatorio de veiculos atualmente no estacionamento" << endl;
            if(registrosAtivos.empty()){
                cout << "nenhum veiculo no estacionamento" << endl; 
            } else {
                for(const auto& registro : registrosAtivos){
                    cout<< "  - ";
                    registro.exibirRegistrosAtivos();
                }
            }
            cout << "relatorio de veiculos que sairan" << endl;
            if(registrosSaidos.empty()){
                cout << "nenhum veiculo saiu" << endl; return;
            }
            for(const auto& registro : registrosSaidos){
                cout<< "  - ";
                registro.exibirRegistrocompleto();
            }
        }
};

int main(){
    int opcao;
    string placa, horarioEntrada, horarioSaida, marca, ano;
    Estacionamento estacionamento;
    cout<< "1 - adicionar um veiculo\n2 - registrar saida\n3 - exibir veiculos ativos\n4 - sair\n 5 - gerar relatorio" << endl; cout<< "insira a opcao: "; cin >> opcao;
    do{
        switch (opcao)
        {
        case 1:
            cout<< "insira a placa: "; cin >> placa;
            cout<< "insira a marca: "; cin >> marca;
            cout<< "insira o ano: "; cin >> ano;
            cout<< "insira o horario de entrada: "; cin >> horarioEntrada;
            {
                Veiculo veiculo(placa, marca, ano);
                estacionamento.registrarEntrada(veiculo, horarioEntrada);
            }
            break;
        case 2:
            cout<< "insira a placa: "; cin >> placa;
            cout<< "insira o horario de saida: "; cin >> horarioSaida;
            estacionamento.registrarSaida(placa, horarioSaida);
            break;
        case 3:
            estacionamento.exibitVeiculosAtivos();
            break;
        case 4:
            cout << "saindo..." << endl;
            break;
        case 5:
            estacionamento.gerarRelatorio();
            break;
        default:
            cout << "opcao invalida" << endl;
            break;
        }
        cout<< "insira a opcao: "; cin >> opcao;
    }
    while(opcao != 4);
}

