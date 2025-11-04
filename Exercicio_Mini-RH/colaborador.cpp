#include "colaborador.h"
#include <ctime>

bool bissexto(int ano) {
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

int diasNoMes(int mes, int ano) {
    int dias[] = {31, bissexto(ano) ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return dias[mes - 1];
}

bool validarData(int dia, int mes, int ano) {
    if (ano < 1900 || mes < 1 || mes > 12) return false;
    return dia >= 1 && dia <= diasNoMes(mes, ano);
}

bool fimDeSemana(int dia, int mes, int ano) {
    std::tm time_in = {0, 0, 0, dia, mes - 1, ano - 1900};
    std::mktime(&time_in);
    int wday = time_in.tm_wday; // 0=Domingo, 6=Sábado
    return (wday == 0 || wday == 6);
}
