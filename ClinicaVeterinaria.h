#ifndef CLINICAVETERINARIA_H
#define CLINICAVETERINARIA_H

#include <vector>
#include <string>
#include "Cliente.h"
#include "Animal.h"
#include "Veterinario.h"
#include "Consulta.h"
#include "Tratamento.h"
using namespace std;

class ClinicaVeterinaria
{
private:
    vector<Cliente*> clientes;
    vector<Animal*> animais;
    vector<Veterinario*> veterinarios;
    vector<Consulta*> consultas;
    vector<Tratamento*> tratamentos;

public:
    ~ClinicaVeterinaria();
    void registarCliente(string nome, string telefone);
    bool registarAnimal(string nome, string especie, string raca,
        string dataNasc, string nomeDono);
    void registarVeterinario(string nome, string cedula, string especialidade);
    bool marcarConsulta(string nomeAnimal, string nomeDono,
        string nomeVet, string data, string hora, string obs);
    void listarConsultas() const;
    bool registarTratamento(string nomeAnimal, string nomeDono,
        string dataConsulta, string horaConsulta,
        string desc, string meds);
    void consultarHistoricoAnimal(string nomeAnimal, string nomeDono) const;
    void listarClientes() const;
    void listarAnimais() const;
    void listarVeterinarios() const;
    bool removerCliente(string nome);
    bool removerAnimal(string nome, string nomeDono);
    bool removerVeterinario(string nome);
    Cliente* encontrarCliente(string nome) const;
    Animal* encontrarAnimal(string nome, Cliente* dono) const;
    Veterinario* encontrarVeterinario(string nome) const;
    Consulta* encontrarConsulta(Animal* animal, string data, string hora) const;
    bool horarioDisponivel(Veterinario* vet, string data, string hora) const;
    bool animalDisponivel(Animal* animal, string data, string hora) const;
    void exportarClientesAnimais(const string& filename) const;
    void importarClientesAnimais(const string& filename);
};
#endif