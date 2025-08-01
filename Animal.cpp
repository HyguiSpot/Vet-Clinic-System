#include "Animal.h"
#include "Consulta.h"
#include "Cliente.h"
#include "Tratamento.h"
#include <iostream>
using namespace std;

Animal::Animal(string nome, string especie, string raca,
    string dataNasc, Cliente* dono)
    : nome(nome), especie(especie), raca(raca),
    dataNascimento(dataNasc), dono(dono) 
{
}

void Animal::adicionarConsulta(Consulta* consulta)
{
    consultas.push_back(consulta);
}

void Animal::removerConsulta(Consulta* consulta)
{
    for (auto it = consultas.begin(); it != consultas.end(); ++it)
    {
        if (*it == consulta) 
        {
            consultas.erase(it);
            break;
        }
    }
}

string Animal::getNome() const
{
    return nome;
}

string Animal::getEspecie() const
{
    return especie;
}

string Animal::getRaca() const
{
    return raca;
}

Cliente* Animal::getDono() const
{
    return dono;
}

void Animal::mostrarHistorico() const
{
    cout << "\nHistorico de " << nome << ":\n";
    if (consultas.empty()) 
    {
        cout << "  Nenhuma consulta registada.\n";
        return;
    }
    for (const auto& consulta : consultas) 
    {
        cout << "  Data: " << consulta->getData()
            << " | Hora: " << consulta->getHora()
            << "\n  Veterinario: " << consulta->getVeterinario()->getNome()
            << "\n  Observacoes: " << consulta->getObservacoes() << "\n";

        if (consulta->temTratamento())
        {
            cout << "  Tratamento: "
                << consulta->getTratamento()->getDescricao() << "\n";
            cout << "  Medicamentos: "
                << consulta->getTratamento()->getMedicamentos() << "\n";
        }
        cout << "------------------------\n";
    }
}