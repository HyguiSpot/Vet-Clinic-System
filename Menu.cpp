#include "Menu.h"
#include <cctype>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <cctype>
#include <string>
#ifdef _WIN32
#include <windows.h>
#else
#include <cstdlib>
#endif

using namespace std;

bool Menu::validarNome(const string& nome) const 
{
    if (nome.empty()) return false;
    for (char c : nome) {
        if (!isalpha(c) && c != ' ' && c != '-' && c != '\'') 
        {
            return false;
        }
    }
    return true;
}

bool Menu::validarTelefone(const string& telefone) const
{
    std::string numeroLimpo;
    for (char c : telefone) 
    {
        if (c != ' ') 
        {
            numeroLimpo += c;
        }
    }

    size_t tamanho = numeroLimpo.size();

    if (!numeroLimpo.empty() && numeroLimpo[0] == '+') 
    {
        if (tamanho < 2 || tamanho > 13) return false;

        for (size_t i = 1; i < tamanho; ++i) 
        {
            if (!std::isdigit(static_cast<unsigned char>(numeroLimpo[i]))) 
            {
                return false;
            }
        }
        return true;
    }
    else 
    {
        if (tamanho != 9) return false;
        for (char c : numeroLimpo) 
        {
            if (!std::isdigit(static_cast<unsigned char>(c))) 
            {
                return false;
            }
        }
        return true;
    }
}

bool Menu::validarData(const string& data) const 
{
    if (data.length() != 10) return false;
    if (data[2] != '/' || data[5] != '/') return false;

    try 
    {
        int dia = stoi(data.substr(0, 2));
        int mes = stoi(data.substr(3, 2));
        int ano = stoi(data.substr(6, 4));

        if (ano < 1900 || ano > 2100) return false;
        if (mes < 1 || mes > 12) return false;
        if (dia < 1) return false;
        if (mes == 2) 
        {
            bool bissexto = (ano % 4 == 0 && (ano % 100 != 0 || ano % 400 == 0));
            if (dia > (bissexto ? 29 : 28)) return false;
        }
        else if (mes == 4 || mes == 6 || mes == 9 || mes == 11) 
        {
            if (dia > 30) return false;
        }
        else 
        {
            if (dia > 31) return false;
        }

        return true;
    }
    catch (...) 
    {
        return false;
    }
}

bool Menu::validarHora(const string& hora) const 
{
    if (hora.length() != 5) return false;
    if (hora[2] != ':') return false;

    try 
    {
        int horas = stoi(hora.substr(0, 2));
        int minutos = stoi(hora.substr(3, 2));

        if (horas < 0 || horas > 23) return false;
        if (minutos < 0 || minutos > 59) return false;
        return true;
    }
    catch (...) 
    {
        return false;
    }
}

bool Menu::validarDataFutura(const string& data) const 
{
    time_t agora = time(0);
    tm dataAtual;
    localtime_s(&dataAtual, &agora);

    try 
    {
        int dia = stoi(data.substr(0, 2));
        int mes = stoi(data.substr(3, 2)) - 1; // tm_mes é 0-11
        int ano = stoi(data.substr(6, 4)) - 1900; // tm_ano é desde 1900

        tm dataConsulta = { 0 };
        dataConsulta.tm_mday = dia;
        dataConsulta.tm_mon = mes;
        dataConsulta.tm_year = ano;
        time_t timeConsulta = mktime(&dataConsulta);
        return timeConsulta > agora;
    }
    catch (...) 
    {
        return false;
    }
}

bool Menu::confirmarOperacao(const string& mensagem) const 
{
    cout << mensagem << " (s/n): ";
    string resposta;
    getline(cin, resposta);
    return (resposta == "s" || resposta == "S");
}

void Menu::limparTela() const 
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void Menu::mostrarCabecalho() const 
{
    cout << R"(
      ___         ___                       ___           ___           ___          _____          ___     
     /  /\       /  /\          ___        /  /\         /  /\         /__/\        /  /::\        /  /\    
    /  /::\     /  /:/_        /  /\      /  /:/_       /  /::\        \  \:\      /  /:/\:\      /  /:/_   
   /  /:/\:\   /  /:/ /\      /  /:/     /  /:/ /\     /  /:/\:\        \  \:\    /  /:/  \:\    /  /:/ /\  
  /  /:/~/:/  /  /:/ /:/_    /  /:/     /  /:/ /::\   /  /:/~/::\   ___  \  \:\  /__/:/ \__\:|  /  /:/ /:/_ 
 /__/:/ /:/  /__/:/ /:/ /\  /  /::\    /__/:/ /:/\:\ /__/:/ /:/\:\ /__/\  \__\:\ \  \:\ /  /:/ /__/:/ /:/ /\
 \  \:\/:/   \  \:\/:/ /:/ /__/:/\:\   \  \:\/:/~/:/ \  \:\/:/__\/ \  \:\ /  /:/  \  \:\  /:/  \  \:\/:/ /:/
  \  \::/     \  \::/ /:/  \__\/  \:\   \  \::/ /:/   \  \::/       \  \:\  /:/    \  \:\/:/    \  \::/ /:/ 
   \  \:\      \  \:\/:/        \  \:\   \__\/ /:/     \  \:\        \  \:\/:/      \  \::/      \  \:\/:/  
    \  \:\      \  \::/          \__\/     /__/:/       \  \:\        \  \::/        \__\/        \  \::/   
     \__\/       \__\/                     \__\/         \__\/         \__\/                       \__\/    
                                                                                                                                                                                                                                                        
)" << endl;
    cout << "======================================\n";
    cout << "      CLINICA VETERINARIA PETSAUDE     \n";
    cout << "======================================\n";
}

void Menu::limparBuffer() const 
{
    cin.clear();
    cin.ignore(10000, '\n');
}

void Menu::pausa() const 
{
    cout << "\nPressione Enter para continuar...";
    limparBuffer();
}

void Menu::mostrarMenuPrincipal() const 
{
    limparTela();
    mostrarCabecalho();
    cout << "\n";
    cout << " 1. Registar novo cliente\n";
    cout << " 2. Registar novo animal\n";
    cout << " 3. Registar novo veterinario\n";
    cout << " 4. Marcar consulta\n";
    cout << " 5. Listar consultas agendadas\n";
    cout << " 6. Registar tratamento\n";
    cout << " 7. Consultar historico de um animal\n";
    cout << " 8. Listar clientes\n";
    cout << " 9. Listar animais\n";
    cout << "10. Listar veterinarios\n";
    cout << "11. Remover cliente\n";
    cout << "12. Remover animal\n";
    cout << "13. Remover veterinario\n";
    cout << "14. Sair\n";
    cout << "\n";
    cout << "======================================\n";
    cout << "Escolha uma opcao: \n";
}

void Menu::executar() 
{
    int escolha;
    bool sair = false;

    while (!sair) 
    {
        mostrarMenuPrincipal();
        if (!(cin >> escolha)) 
        {
            limparBuffer();
            cout << "\nEntrada invalida! Por favor insira um numero.\n";
            pausa();
            continue;
        }
        limparBuffer();

        string nome, telefone, especie, raca, data, obs, nomeDono, nomeAnimal;
        string nomeVet, desc, meds, hora;

        switch (escolha) 
        {
        case 1: 
        {
            cout << "\n>>>>> Registar Cliente <<<<<\n";
            do 
            {
                cout << "Nome: ";
                getline(cin, nome);
                if (!validarNome(nome)) 
                {
                    cout << "Nome invalido! Use apenas letras e espacos.\n";
                }
            } while (!validarNome(nome));

            do 
            {
                cout << "Telefone: ";
                getline(cin, telefone);
                if (!validarTelefone(telefone)) 
                {
                    cout << "Telefone invalido! Use apenas numeros e '+'\n";
                }
            } while (!validarTelefone(telefone));

            clinica.registarCliente(nome, telefone);
            cout << "\nCliente registado com sucesso!\n";
            pausa();
            break;
        }

        case 2: 
        {
            cout << "\n>>>>> Registar Animal <<<<<\n";
            cout << "Nome do dono: ";
            getline(cin, nomeDono);

            do 
            {
                cout << "Nome do animal: ";
                getline(cin, nomeAnimal);
                if (!validarNome(nomeAnimal)) 
                {
                    cout << "Nome invalido! Use apenas letras e espacos.\n";
                }
            } while (!validarNome(nomeAnimal));

            cout << "Especie: ";
            getline(cin, especie);
            cout << "Raca: ";
            getline(cin, raca);

            do 
            {
                cout << "Data nascimento (DD/MM/AAAA): ";
                getline(cin, data);
                if (!validarData(data)) 
                {
                    cout << "Data invalida! Formato DD/MM/AAAA.\n";
                }
            } while (!validarData(data));

            if (clinica.registarAnimal(nomeAnimal, especie, raca, data, nomeDono)) 
            {
                cout << "\nAnimal registado com sucesso!\n";
            }
            else 
            {
                cout << "\nFalha ao registar animal! Dono nao encontrado.\n";
            }
            pausa();
            break;
        }

        case 3: 
        {
            cout << "\n>>>>> Registar Veterinario <<<<<\n";

            do 
            {
                cout << "Nome: ";
                getline(cin, nome);
                if (!validarNome(nome)) 
                {
                    cout << "Nome invalido! Use apenas letras e espacos.\n";
                }
            } while (!validarNome(nome));

            cout << "Cedula profissional: ";
            getline(cin, telefone);

            cout << "Especialidade: ";
            getline(cin, especie);

            clinica.registarVeterinario(nome, telefone, especie);
            cout << "\nVeterinario registado com sucesso!\n";
            pausa();
            break;
        }

        case 4: 
        {
            cout << "\n>>>>> Marcar Consulta <<<<<\n";

            cout << "Nome do animal: ";
            getline(cin, nomeAnimal);
            cout << "Nome do dono: ";
            getline(cin, nomeDono);
            cout << "Nome do veterinario: ";
            getline(cin, nomeVet);

            string dataValida, horaValida;
            bool dataFutura = false;

            do 
            {
                cout << "Data (DD/MM/AAAA): ";
                getline(cin, data);

                if (!validarData(data)) 
                {
                    cout << "Data invalida! Formato DD/MM/AAAA.\n";
                    continue;
                }

                if (!validarDataFutura(data)) 
                {
                    cout << "A data deve ser futura!\n";
                }
                else 
                {
                    dataFutura = true;
                }
            } while (!validarData(data) || !dataFutura);

            do 
            {
                cout << "Hora (HH:MM): ";
                getline(cin, hora);
                if (!validarHora(hora)) 
                {
                    cout << "Hora invalida! Formato HH:MM.\n";
                }
            } while (!validarHora(hora));

            cout << "Observacoes: ";
            getline(cin, obs);

            if (clinica.marcarConsulta(nomeAnimal, nomeDono, nomeVet, data, hora, obs)) 
            {
                cout << "\nConsulta marcada com sucesso!\n";
            }
            else 
            {
                cout << "\nFalha ao marcar consulta!\n";
            }
            pausa();
            break;
        }

        case 5: 
        {
            cout << "\n>>>>> Consultas Agendadas <<<<<\n";
            clinica.listarConsultas();
            pausa();
            break;
        }

        case 6: 
        {
            cout << "\n>>>>> Registar Tratamento <<<<<\n";

            cout << "Nome do animal: ";
            getline(cin, nomeAnimal);
            cout << "Nome do dono: ";
            getline(cin, nomeDono);

            do 
            {
                cout << "Data da consulta (DD/MM/AAAA): ";
                getline(cin, data);
                if (!validarData(data)) 
                {
                    cout << "Data invalida! Formato DD/MM/AAAA.\n";
                }
            } while (!validarData(data));

            do 
            {
                cout << "Hora da consulta (HH:MM): ";
                getline(cin, hora);
                if (!validarHora(hora)) 
                {
                    cout << "Hora invalida! Formato HH:MM.\n";
                }
            } while (!validarHora(hora));

            cout << "Descricao do tratamento: ";
            getline(cin, desc);
            cout << "Medicamentos: ";
            getline(cin, meds);

            if (clinica.registarTratamento(nomeAnimal, nomeDono, data, hora, desc, meds)) 
            {
                cout << "\nTratamento registado com sucesso!\n";
            }
            else 
            {
                cout << "\nFalha ao registar tratamento!\n";
            }
            pausa();
            break;
        }

        case 7: 
        {
            cout << "\n>>>>> Historico Animal <<<<<\n";

            cout << "Nome do animal: ";
            getline(cin, nomeAnimal);
            cout << "Nome do dono: ";
            getline(cin, nomeDono);

            clinica.consultarHistoricoAnimal(nomeAnimal, nomeDono);
            pausa();
            break;
        }

        case 8: 
        {
            cout << "\n>>>>> Lista de Clientes <<<<<\n";
            clinica.listarClientes();
            pausa();
            break;
        }

        case 9: 
        {
            cout << "\n>>>>> Lista de Animais <<<<<\n";
            clinica.listarAnimais();
            pausa();
            break;
        }

        case 10: 
        {
            cout << "\n>>>>> Lista de Veterinarios <<<<<\n";
            clinica.listarVeterinarios();
            pausa();
            break;
        }

        case 11: 
        {
            cout << "\n>>>>> Remover Cliente <<<<<\n";
            cout << "Nome do cliente: ";
            getline(cin, nome);

            if (!confirmarOperacao("Tem certeza que deseja remover o cliente e todos os seus registros associados?")) 
            {
                cout << "\nOperacao cancelada!\n";
                pausa();
                break;
            }

            if (clinica.removerCliente(nome)) 
            {
                cout << "\nCliente removido com sucesso!\n";
            }
            else {
                cout << "\nFalha ao remover cliente! Cliente nao encontrado.\n";
            }
            pausa();
            break;
        }

        case 12: 
        {
            cout << "\n>>>>> Remover Animal <<<<<\n";
            cout << "Nome do dono: ";
            getline(cin, nomeDono);
            cout << "Nome do animal: ";
            getline(cin, nomeAnimal);

            if (!confirmarOperacao("Tem certeza que deseja remover o animal e todos os seus registros associados?")) 
            {
                cout << "\nOperacao cancelada!\n";
                pausa();
                break;
            }

            if (clinica.removerAnimal(nomeAnimal, nomeDono)) 
            {
                cout << "\nAnimal removido com sucesso!\n";
            }
            else 
            {
                cout << "\nFalha ao remover animal! Animal ou dono nao encontrados.\n";
            }
            pausa();
            break;
        }

        case 13: 
        {
            cout << "\n>>>>> Remover Veterinario <<<<<\n";
            cout << "Nome do veterinario: ";
            getline(cin, nome);

            if (!confirmarOperacao("Tem certeza que deseja remover o veterinario e todos os seus registros associados?")) 
            {
                cout << "\nOperacao cancelada!\n";
                pausa();
                break;
            }

            if (clinica.removerVeterinario(nome)) 
            {
                cout << "\nVeterinario removido com sucesso!\n";
            }
            else 
            {
                cout << "\nFalha ao remover veterinario! Veterinario nao encontrado.\n";
            }
            pausa();
            break;
        }

        case 14: 
        {
            sair = true;
            cout << "\nA sair do sistema...\n";
            break;
        }

        default: 
        {
            cout << "\nOpcao invalida! Tente novamente.\n";
            pausa();
        }
        }
    }
}