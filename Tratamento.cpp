#include "Tratamento.h"
#include "Consulta.h"

Tratamento::Tratamento(Consulta* consulta, string desc, string meds)
    : consultaAssociada(consulta), descricao(desc), medicamentosPrescritos(meds)
{
    consulta->associarTratamento(this);
}

string Tratamento::getDescricao() const
{
    return descricao;
}

string Tratamento::getMedicamentos() const
{
    return medicamentosPrescritos;
}