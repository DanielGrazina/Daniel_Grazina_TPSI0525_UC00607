#include "io.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <limits>

std::string cifra(const std::string& texto, int chave) {
    std::string r;
    for (unsigned char c : texto) {
        if ((c >= 'A' && c <= 'Z'))
            r += char('A' + (c - 'A' + chave) % 26);
        else if ((c >= 'a' && c <= 'z'))
            r += char('a' + (c - 'a' + chave) % 26);
        else if ((c >= '0' && c <= '9'))
            r += char('0' + (c - '0' + chave) % 10);
        else
            r += c; // mantém acentos, espaços, ç, etc.
    }
    return r;
}

std::string decifra(const std::string& texto, int chave) {
    std::string r;
    for (unsigned char c : texto) {
        if ((c >= 'A' && c <= 'Z'))
            r += char('A' + (c - 'A' - chave + 26) % 26);
        else if ((c >= 'a' && c <= 'z'))
            r += char('a' + (c - 'a' - chave + 26) % 26);
        else if ((c >= '0' && c <= '9'))
            r += char('0' + (c - '0' - chave + 10) % 10);
        else
            r += c;
    }
    return r;
}

void limparEcra() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pausa() {
    std::cout << "\nPrima ENTER para continuar...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}


void guardarDados(const std::vector<Colaborador>& lista) {
    std::ofstream f("dados.txt", std::ios::trunc);
    for (auto& c : lista) {
        f << cifra(c.nome) << ";";
        for (auto& [data, tipo] : c.marcacoes)
            f << data << ":" << tipo << ",";
        f << "\n";
    }
}

void carregarDados(std::vector<Colaborador>& lista) {
    std::ifstream f("dados.txt");
    if (!f.is_open()) return;

    std::string linha;
    while (std::getline(f, linha)) {
        if (linha.empty()) continue;

        std::stringstream ss(linha);
        std::string nomeCifrado;
        std::getline(ss, nomeCifrado, ';');

        Colaborador c;
        c.nome = decifra(nomeCifrado);

        std::string parteMarcacoes;
        std::getline(ss, parteMarcacoes);

        std::stringstream sm(parteMarcacoes);
        std::string item;
        while (std::getline(sm, item, ',')) {
            if (item.size() < 12) continue; // evitar erros
            std::string data = item.substr(0, 10);
            char tipo = item.back();
            c.marcacoes[data] = tipo;
        }

        lista.push_back(c);
    }
}

void listarColaboradores(const std::vector<Colaborador>& lista) {
    std::cout << "\n--- Lista de Colaboradores ---\n";
    for (size_t i = 0; i < lista.size(); ++i)
        std::cout << i+1 << ". " << lista[i].nome << "\n";
    std::cout << "------------------------------\n";
}

void adicionarColaborador(std::vector<Colaborador>& lista) {
    std::string nome;
    std::cout << "Nome do colaborador: ";
    std::getline(std::cin, nome);
    for (auto& c : lista)
        if (c.nome == nome) {
            std::cout << "Já existe colaborador com esse nome!\n";
            return;
        }
    Colaborador novo;
    novo.nome = nome;
    lista.push_back(novo);
    std::cout << "Colaborador adicionado!\n";
}

void marcarDia(std::vector<Colaborador>& lista, char tipo) {
    if (lista.empty()) { std::cout << "Sem colaboradores!\n"; return; }
    listarColaboradores(lista);
    int i;
    std::cout << "Escolha número: "; std::cin >> i;
    std::cin.ignore();
    if (i < 1 || i > (int)lista.size()) return;

    int dia, mes, ano;
    std::cout << "Data (dia mes ano): ";
    std::cin >> dia >> mes >> ano;
    std::cin.ignore();

    if (!validarData(dia, mes, ano)) { std::cout << "Data inválida!\n"; return; }
    if (fimDeSemana(dia, mes, ano)) { std::cout << "Fim de semana!\n"; return; }

    std::ostringstream oss;
    oss << std::setw(4) << std::setfill('0') << ano << "-"
        << std::setw(2) << mes << "-"
        << std::setw(2) << dia;

    std::string data = oss.str();
    auto& c = lista[i-1];

    if (c.marcacoes.count(data) && c.marcacoes[data] == tipo) {
        c.marcacoes.erase(data);
        std::cout << "Marcação removida.\n";
    } else {
        c.marcacoes[data] = tipo;
        std::cout << "Dia marcado.\n";
    }
}

void verCalendario(const std::vector<Colaborador>& lista) {
    if (lista.empty()) { std::cout << "Sem colaboradores!\n"; return; }
    listarColaboradores(lista);
    int i;
    std::cout << "Escolha número: "; std::cin >> i;
    std::cin.ignore();
    if (i < 1 || i > (int)lista.size()) return;
    int mes, ano;
    std::cout << "Mês e Ano: "; std::cin >> mes >> ano;
    std::cin.ignore();

    int dias = diasNoMes(mes, ano);
    std::cout << "\nCalendário de " << lista[i-1].nome << " (" << mes << "/" << ano << ")\n";
    std::cout << " D  S  T  Q  Q  S  S\n";

    std::tm t = {0,0,0,1,mes-1,ano-1900};
    std::mktime(&t);
    int wday = t.tm_wday;

    for (int j = 0; j < wday; ++j) std::cout << "   ";

    for (int d = 1; d <= dias; ++d) {
        std::ostringstream oss;
        oss << std::setw(4) << std::setfill('0') << ano << "-"
            << std::setw(2) << mes << "-"
            << std::setw(2) << d;
        std::string data = oss.str();
        char simbolo = ' ';
        auto it = lista[i-1].marcacoes.find(data);
        if (it != lista[i-1].marcacoes.end()) simbolo = it->second;
        else if (fimDeSemana(d, mes, ano)) simbolo = '.';
        std::cout << std::setw(2) << d << simbolo << " ";
        if ((wday + d) % 7 == 0) std::cout << "\n";
    }
    std::cout << "\n";
}
