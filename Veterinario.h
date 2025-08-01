#ifndef VETERINARIO_H
#define VETERINARIO_H

#include <string>
using namespace std;

class Veterinario
{
private:
    string nome;
    string cedulaProfissional;
    string especialidade;
public:
    Veterinario(string nome, string cedula, string especialidade);
    string getNome() const;
    string getCedula() const;
    string getEspecialidade() const;
};
#endif