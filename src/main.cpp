#include "Jogo.h"

#include <exception>
#include <iostream>

int main()
{
    try
    {
        Controle::Jogo jogo;
        jogo.executar();
        return 0;
    }
    catch (const std::exception& erro)
    {
        std::cerr << "Erro ao iniciar ou executar o jogo: "
                  << erro.what() << std::endl;
        return 1;
    }
}
