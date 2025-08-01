#ifndef CLIENTE_H
#define CLIENTE_H

#include <string>
#include <vector>
using namespace std;

class Animal;

class Cliente
{
private:
    string nome;
    string numeroTelefone;
    vector<Animal*> animais;

public:
    Cliente(string nome, string telefone);
    void adicionarAnimal(Animal* animal);
    void removerAnimal(Animal* animal);
    string getNome() const;
    string getTelefone() const;
    void listarAnimais() const;
};

#endif