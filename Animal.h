#ifndef ANIMAL_H
#define ANIMAL_H

#include <string>
#include <vector>
using namespace std;

class Cliente;
class Consulta;

class Animal
{
private:
    string nome;
    string especie;
    string raca;
    string dataNascimento;
    Cliente* dono;
    vector<Consulta*> consultas;
public:
    Animal(string nome, string especie, string raca,
        string dataNasc, Cliente* dono);
    void adicionarConsulta(Consulta* consulta);
    void removerConsulta(Consulta* consulta);
    string getNome() const;
    string getEspecie() const;
    string getRaca() const;
    Cliente* getDono() const;
    void mostrarHistorico() const;
};
#endif