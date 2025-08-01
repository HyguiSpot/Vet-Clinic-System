#include "Veterinario.h"
using namespace std;

Veterinario::Veterinario(string nome, string cedula, string especialidade)
    : nome(nome), cedulaProfissional(cedula), especialidade(especialidade) 
{
}

string Veterinario::getNome() const
{
    return nome;
}

string Veterinario::getCedula() const
{
    return cedulaProfissional;
}

string Veterinario::getEspecialidade() const
{
    return especialidade;
}