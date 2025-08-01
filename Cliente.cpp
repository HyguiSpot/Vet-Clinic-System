#include "Cliente.h"
#include "Animal.h"
#include <iostream>
using namespace std;

Cliente::Cliente(string nome, string telefone)
    : nome(nome), numeroTelefone(telefone) {}

void Cliente::adicionarAnimal(Animal* animal)
{
    animais.push_back(animal);
}

void Cliente::removerAnimal(Animal* animal)
{
    for (auto it = animais.begin(); it != animais.end(); ++it)
    {
        if (*it == animal) 
        {
            animais.erase(it);
            break;
        }
    }
}

string Cliente::getNome() const
{
    return nome;
}

string Cliente::getTelefone() const
{
    return numeroTelefone;
}

void Cliente::listarAnimais() const
{
    if (animais.empty()) {
        cout << "  Nenhum animal registado\n";
        return;
    }
    for (const auto& animal : animais)
    {
        cout << "  - " << animal->getNome()
            << " (" << animal->getEspecie() << ")\n";
    }
}