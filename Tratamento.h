#ifndef TRATAMENTO_H
#define TRATAMENTO_H

#include <string>
using namespace std;

class Consulta;

class Tratamento
{
private:
    Consulta* consultaAssociada;
    string descricao;
    string medicamentosPrescritos;

public:
    Tratamento(Consulta* consulta, string desc, string meds);
    string getDescricao() const;
    string getMedicamentos() const;
};

#endif