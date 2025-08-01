#ifndef CONSULTA_H
#define CONSULTA_H

#include <string>
#include "Animal.h"
#include "Veterinario.h"
using namespace std;

class Tratamento;

class Consulta
{
private:
    Animal* animal;
    Veterinario* veterinario;
    string data;
    string hora;
    string observacoes;
    Tratamento* tratamento;

public:
    Consulta(Animal* animal, Veterinario* vet, string data, string hora, string obs);
    ~Consulta();
    void associarTratamento(Tratamento* tratamento);
    bool temTratamento() const;
    Animal* getAnimal() const;
    Veterinario* getVeterinario() const;
    string getData() const;
    string getHora() const;
    string getObservacoes() const;
    Tratamento* getTratamento() const;
};
#endif