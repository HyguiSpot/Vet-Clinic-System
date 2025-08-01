#ifndef MENU_H
#define MENU_H

#include "ClinicaVeterinaria.h"
#include <iostream>
#include <limits>
using namespace std;

class Menu 
{
private:
    ClinicaVeterinaria clinica;
    void mostrarCabecalho() const;
    void limparBuffer() const;
    void pausa() const;
    void limparTela() const;
    bool validarNome(const string& nome) const;
    bool validarTelefone(const string& telefone) const;
    bool validarData(const string& data) const;
    bool validarHora(const string& hora) const;
    bool validarDataFutura(const string& data) const;
    bool confirmarOperacao(const string& mensagem) const;

public:
    void executar();
    void mostrarMenuPrincipal() const;
};
#endif