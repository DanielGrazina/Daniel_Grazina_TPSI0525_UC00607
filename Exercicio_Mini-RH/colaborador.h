#ifndef COLABORADOR_H
#define COLABORADOR_H

#include <string>
#include <map>

struct Colaborador {
    std::string nome;

    /* 
        Estrutura da data: "YYYY-MM-DD"
        'F' (férias) ou 'X' (falta) 
    */

    std::map<std::string, char> marcacoes;
};

bool validarData(int dia, int mes, int ano);
bool fimDeSemana(int dia, int mes, int ano);
bool bissexto(int ano);
int diasNoMes(int mes, int ano);

#endif
