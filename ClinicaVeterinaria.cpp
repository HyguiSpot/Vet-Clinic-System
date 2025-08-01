#include "ClinicaVeterinaria.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>
using namespace std;

ClinicaVeterinaria::~ClinicaVeterinaria() 
{
    for (auto t : tratamentos) delete t;
    for (auto c : consultas) delete c;
    for (auto a : animais) delete a;
    for (auto v : veterinarios) delete v;
    for (auto c : clientes) delete c;
}

void ClinicaVeterinaria::registarCliente(string nome, string telefone)
{
    if (nome.empty() || telefone.empty()) 
    {
        cout << "\n[ERRO] Nome ou telefone tem que ser preenchido!\n";
        return;
    }
    clientes.push_back(new Cliente(nome, telefone));
}

bool ClinicaVeterinaria::registarAnimal(string nome, string especie, string raca,
    string dataNasc, string nomeDono)
{
    Cliente* dono = encontrarCliente(nomeDono);
    if (dono)
    {
        for (Animal* a : animais) 
        {
            if (a->getDono() == dono && a->getNome() == nome) 
            {
                cout << "\n[ERRO] Ja existe um animal com este nome associado a este dono!\n";
                return false;
            }
        }
        Animal* novoAnimal = new Animal(nome, especie, raca, dataNasc, dono);
        animais.push_back(novoAnimal);
        dono->adicionarAnimal(novoAnimal);
        return true;
    }
    return false;
}

void ClinicaVeterinaria::registarVeterinario(string nome, string cedula, string especialidade)
{
    veterinarios.push_back(new Veterinario(nome, cedula, especialidade));
}

bool ClinicaVeterinaria::marcarConsulta(string nomeAnimal, string nomeDono,
    string nomeVet, string data, string hora, string obs)
{
    Cliente* dono = encontrarCliente(nomeDono);
    if (!dono)
    {
        cout << "\n[ERRO] Dono nao encontrado!\n";
        return false;
    }

    Animal* animal = encontrarAnimal(nomeAnimal, dono);
    if (!animal)
    {
        cout << "\n[ERRO] Animal nao encontrado!\n";
        return false;
    }

    Veterinario* vet = encontrarVeterinario(nomeVet);
    if (!vet)
    {
        cout << "\n[ERRO] Veterinario nao encontrado!\n";
        return false;
    }

    if (!horarioDisponivel(vet, data, hora))
    {
        cout << "\n[ERRO] Veterinario ja tem consulta neste horario!\n";
        return false;
    }

    if (!animalDisponivel(animal, data, hora))
    {
        cout << "\n[ERRO] Animal ja tem consulta neste horario!\n";
        return false;
    }

    Consulta* novaConsulta = new Consulta(animal, vet, data, hora, obs);
    consultas.push_back(novaConsulta);
    animal->adicionarConsulta(novaConsulta);
    return true;
}

void ClinicaVeterinaria::listarConsultas() const
{
    if (consultas.empty()) 
    {
        cout << "\n--- Nenhuma consulta agendada ---\n";
        return;
    }
    cout << "\n--- Consultas Agendadas ---\n";
    for (const auto& consulta : consultas)
    {
        cout << "Animal: " << consulta->getAnimal()->getNome()
            << " | Dono: " << consulta->getAnimal()->getDono()->getNome()
            << " | Vet: " << consulta->getVeterinario()->getNome()
            << " | Data: " << consulta->getData()
            << " | Hora: " << consulta->getHora()
            << "\n------------------------------------------------\n";
    }
}

bool ClinicaVeterinaria::registarTratamento(string nomeAnimal, string nomeDono,
    string dataConsulta, string horaConsulta,
    string desc, string meds)
{
    Cliente* dono = encontrarCliente(nomeDono);
    if (!dono)
    {
        cout << "\n[ERRO] Dono nao encontrado!\n";
        return false;
    }

    Animal* animal = encontrarAnimal(nomeAnimal, dono);
    if (!animal)
    {
        cout << "\n[ERRO] Animal nao encontrado!\n";
        return false;
    }

    Consulta* consulta = encontrarConsulta(animal, dataConsulta, horaConsulta);
    if (!consulta)
    {
        cout << "\n[ERRO] Consulta nao encontrada!\n";
        return false;
    }

    if (consulta->temTratamento())
    {
        cout << "\n[ERRO] Ja existe tratamento registado para esta consulta!\n";
        return false;
    }

    Tratamento* novoTratamento = new Tratamento(consulta, desc, meds);
    tratamentos.push_back(novoTratamento);
    return true;
}

void ClinicaVeterinaria::consultarHistoricoAnimal(string nomeAnimal, string nomeDono) const
{
    Cliente* dono = encontrarCliente(nomeDono);
    if (!dono) {
        cout << "\n[ERRO] Dono nao encontrado!\n";
        return;
    }

    Animal* animal = encontrarAnimal(nomeAnimal, dono);
    if (animal) 
    {
        animal->mostrarHistorico();
    }
    else {
        cout << "\n[ERRO] Animal nao encontrado!\n";
    }
}

void ClinicaVeterinaria::listarClientes() const
{
    if (clientes.empty())
    {
        cout << "\n--- Nenhum cliente registado ---\n";
        return;
    }
    cout << "\n--- Lista de Clientes ---\n";
    for (const auto& cliente : clientes)
    {
        cout << "Nome: " << cliente->getNome()
            << " | Telefone: " << cliente->getTelefone() << "\n";
        cout << "Animais: \n";
        cliente->listarAnimais();
        cout << "------------------------\n";
    }
}

void ClinicaVeterinaria::listarAnimais() const
{
    if (animais.empty())
    {
        cout << "\n--- Nenhum animal registado ---\n";
        return;
    }
    cout << "\n--- Lista de Animais ---\n";
    for (const auto& animal : animais) 
    {
        cout << "Nome: " << animal->getNome()
            << " | Especie: " << animal->getEspecie()
            << " | Raca: " << animal->getRaca()
            << " | Dono: " << animal->getDono()->getNome() << "\n";
    }
}

void ClinicaVeterinaria::listarVeterinarios() const
{
    if (veterinarios.empty())
    {
        cout << "\n--- Nenhum veterinario registado ---\n";
        return;
    }
    cout << "\n--- Lista de Veterinarios ---\n";
    for (const auto& vet : veterinarios)
    {
        cout << "Nome: " << vet->getNome()
            << " | Cedula: " << vet->getCedula()
            << " | Especialidade: " << vet->getEspecialidade() << "\n";
    }
}

bool ClinicaVeterinaria::removerCliente(string nome)
{
    Cliente* cliente = encontrarCliente(nome);
    if (!cliente)
    {
        return false;
    }

    vector<Animal*> animaisDoCliente;
    for (auto animal : animais)
    {
        if (animal->getDono() == cliente)
        {
            animaisDoCliente.push_back(animal);
        }
    }

    for (auto animal : animaisDoCliente)
    {
        removerAnimal(animal->getNome(), nome);
    }

    auto it = find(clientes.begin(), clientes.end(), cliente);
    if (it != clientes.end())
    {
        clientes.erase(it);
        delete cliente;
        return true;
    }
    return false;
}

bool ClinicaVeterinaria::removerAnimal(string nome, string nomeDono)
{
    Cliente* dono = encontrarCliente(nomeDono);
    if (!dono)
    {
        return false;
    }

    Animal* animal = encontrarAnimal(nome, dono);
    if (!animal)
    {
        return false;
    }

    vector<Consulta*> consultasDoAnimal;
    for (auto consulta : consultas)
    {
        if (consulta->getAnimal() == animal)
        {
            consultasDoAnimal.push_back(consulta);
        }
    }

    for (auto consulta : consultasDoAnimal)
    {
        if (consulta->temTratamento())
        {
            Tratamento* tratamento = consulta->getTratamento();
            auto itTrat = find(tratamentos.begin(), tratamentos.end(), tratamento);
            if (itTrat != tratamentos.end())
            {
                tratamentos.erase(itTrat);
                delete tratamento;
            }
        }

        auto itCons = find(consultas.begin(), consultas.end(), consulta);
        if (itCons != consultas.end())
        {
            consultas.erase(itCons);
            delete consulta;
        }
    }

    auto itAnim = find(animais.begin(), animais.end(), animal);
    if (itAnim != animais.end())
    {
        animais.erase(itAnim);
        dono->removerAnimal(animal);
        delete animal;
        return true;
    }
    return false;
}

bool ClinicaVeterinaria::removerVeterinario(string nome)
{
    Veterinario* vet = encontrarVeterinario(nome);
    if (!vet) 
    {
        return false;
    }

    vector<Consulta*> consultasDoVet;
    for (auto consulta : consultas)
    {
        if (consulta->getVeterinario() == vet)
        {
            consultasDoVet.push_back(consulta);
        }
    }

    for (auto consulta : consultasDoVet)
    {
        Animal* animal = consulta->getAnimal();
        animal->removerConsulta(consulta);

        if (consulta->temTratamento())
        {
            Tratamento* tratamento = consulta->getTratamento();
            auto itTrat = find(tratamentos.begin(), tratamentos.end(), tratamento);
            if (itTrat != tratamentos.end())
            {
                tratamentos.erase(itTrat);
                delete tratamento;
            }
        }

        auto itCons = find(consultas.begin(), consultas.end(), consulta);
        if (itCons != consultas.end())
        {
            consultas.erase(itCons);
            delete consulta;
        }
    }

    auto itVet = find(veterinarios.begin(), veterinarios.end(), vet);
    if (itVet != veterinarios.end())
    {
        veterinarios.erase(itVet);
        delete vet;
        return true;
    }
    return false;
}

Cliente* ClinicaVeterinaria::encontrarCliente(string nome) const
{
    for (Cliente* c : clientes)
    {
        if (c->getNome() == nome) return c;
    }
    return nullptr;
}

Animal* ClinicaVeterinaria::encontrarAnimal(string nome, Cliente* dono) const
{
    if (!dono) return nullptr;
    for (Animal* a : animais)
    {
        if (a->getDono() == dono && a->getNome() == nome) return a;
    }
    return nullptr;
}

Veterinario* ClinicaVeterinaria::encontrarVeterinario(string nome) const
{
    for (Veterinario* v : veterinarios) 
    {
        if (v->getNome() == nome) return v;
    }
    return nullptr;
}

Consulta* ClinicaVeterinaria::encontrarConsulta(Animal* animal, string data, string hora) const
{
    for (Consulta* c : consultas)
    {
        if (c->getAnimal() == animal &&
            c->getData() == data &&
            c->getHora() == hora)
        {
            return c;
        }
    }
    return nullptr;
}

bool ClinicaVeterinaria::horarioDisponivel(Veterinario* vet, string data, string hora) const
{
    for (Consulta* c : consultas)
    {
        if (c->getVeterinario() == vet &&
            c->getData() == data &&
            c->getHora() == hora)
        {
            return false;
        }
    }
    return true;
}

bool ClinicaVeterinaria::animalDisponivel(Animal* animal, string data, string hora) const
{
    for (Consulta* c : consultas)
    {
        if (c->getAnimal() == animal &&
            c->getData() == data &&
            c->getHora() == hora)
        {
            return false;
        }
    }
    return true;
}

void ClinicaVeterinaria::exportarClientesAnimais(const string& filename) const 
{
    ofstream ofs(filename);
    for (const auto& cliente : clientes) 
    {
        ofs << "CLIENTE;" << cliente->getNome() << ";" << cliente->getTelefone() << "\n";
    }
}

void ClinicaVeterinaria::importarClientesAnimais(const string& filename) 
{
    ifstream ifs(filename);
    if (!ifs) 
    {
        cout << "\n[ERRO] Nao foi possivel abrir o ficheiro!\n";
        return;
    }
    string line;
    Cliente* currentCliente = nullptr;
    while (getline(ifs, line)) 
    {
        istringstream iss(line);
        string type;
        getline(iss, type, ';');
        if (type == "CLIENTE") 
        {
            string nome, telefone;
            getline(iss, nome, ';');
            getline(iss, telefone, ';');
            registarCliente(nome, telefone);
            currentCliente = encontrarCliente(nome);
        } else if (type == "ANIMAL" && currentCliente) 
        {
            string nome, especie, raca, dataNasc;
            getline(iss, nome, ';');
            getline(iss, especie, ';');
            getline(iss, raca, ';');
            getline(iss, dataNasc, ';');
            registarAnimal(nome, especie, raca, dataNasc, currentCliente->getNome());
        }
    }
}