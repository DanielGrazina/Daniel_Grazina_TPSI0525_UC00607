#include "io.h"
#include <iostream>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::vector<Colaborador> lista;
    carregarDados(lista);

    int opc;
    do
    {
        limparEcra();
        std::cout << "\n==== Mini-Sistema RH ====\n";
        std::cout << "1. Adicionar colaborador\n";
        std::cout << "2. Marcar/Desmarcar Férias\n";
        std::cout << "3. Marcar/Desmarcar Falta\n";
        std::cout << "4. Listar colaboradores\n";
        std::cout << "5. Ver calendário\n";
        std::cout << "0. Sair\n";
        std::cout << "Escolha: ";
        std::cin >> opc;
        std::cin.ignore();

        limparEcra();

        switch (opc)
        {
        case 1:
            adicionarColaborador(lista);
            pausa();
            break;
        case 2:
            marcarDia(lista, 'F');
            pausa();
            break;
        case 3:
            marcarDia(lista, 'X');
            pausa();
            break;
        case 4:
            listarColaboradores(lista);
            pausa();
            break;
        case 5:
            verCalendario(lista);
            pausa();
            break;
        case 0:
            guardarDados(lista);
            std::cout << "Dados guardados. Adeus!\n";
            break;
        default:
            std::cout << "Opção inválida.\n";
            pausa();
        }
    } while (opc != 0);

    return 0;
}
