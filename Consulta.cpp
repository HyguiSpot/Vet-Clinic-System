#include "Consulta.h"
#include "Tratamento.h"

Consulta::Consulta(Animal* animal, Veterinario* vet, string data, string hora, string obs)
    : animal(animal), veterinario(vet), data(data), hora(hora),
    observacoes(obs), tratamento(nullptr) {}

Consulta::~Consulta()
{
    if (tratamento)
    {
        delete tratamento;
    }
}

void Consulta::associarTratamento(Tratamento* tratamento)
{
    this->tratamento = tratamento;
}

bool Consulta::temTratamento() const
{
    return tratamento != nullptr;
}

Animal* Consulta::getAnimal() const
{
    return animal;
}

Veterinario* Consulta::getVeterinario() const
{
    return veterinario;
}

string Consulta::getData() const
{
    return data;
}

string Consulta::getHora() const
{
    return hora;
}

string Consulta::getObservacoes() const
{
    return observacoes;
}

Tratamento* Consulta::getTratamento() const
{
    return tratamento;
}