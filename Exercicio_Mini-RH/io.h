#ifndef IO_H
#define IO_H

#include "colaborador.h"
#include <vector>
#include <string>

std::string cifra(const std::string& texto, int chave = 3);
std::string decifra(const std::string& texto, int chave = 3);

void limparEcra();
void pausa();

void guardarDados(const std::vector<Colaborador>& lista);
void carregarDados(std::vector<Colaborador>& lista);

void listarColaboradores(const std::vector<Colaborador>& lista);
void adicionarColaborador(std::vector<Colaborador>& lista);
void marcarDia(std::vector<Colaborador>& lista, char tipo);
void verCalendario(const std::vector<Colaborador>& lista);

#endif
