#include "Entidades/Animacao.h"
#include "Gerenciadores/Gerenciador_Persistencia.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <vector>

int main()
{
    Entidades::Animacao animacao;
    animacao.configurar(3, 0.05f);
    animacao.atualizar(0.04f);
    assert(animacao.getQuadroAtual() == 0);
    animacao.atualizar(0.02f);
    assert(animacao.getQuadroAtual() == 1);
    animacao.atualizar(0.10f);
    assert(animacao.getQuadroAtual() == 0);

    Gerenciadores::Gerenciador_Persistencia persistencia;
    Gerenciadores::EstadoJogo original;
    original.nomeJogador = "NINJA";
    original.fase = 2;
    original.sementeAleatoria = 123456789;
    original.vidas = 2;
    original.pontos = 145;
    original.frutasColetadas = 4;
    original.checkpointAtivo = true;
    original.jogadorX = 512.5f;
    original.jogadorY = 144.0f;
    original.checkpointX = 960.0f;
    original.checkpointY = 416.0f;

    Gerenciadores::PosicaoObjeto caixa;
    caixa.tipo = "caixa";
    caixa.indice = 3;
    caixa.x = 280.0f;
    caixa.y = 432.0f;
    caixa.ativo = false;
    original.objetos.push_back(caixa);

    Gerenciadores::PosicaoObjeto perigo;
    perigo.tipo = "perigo";
    perigo.indice = 1;
    perigo.x = 745.25f;
    perigo.y = 126.5f;
    perigo.tempo = 1.75f;
    perigo.valorAdicional = -3.25f;
    perigo.ativo = true;
    original.objetos.push_back(perigo);

    assert(persistencia.salvarJogo(original));
    std::ifstream arquivoSalvo("savegame.txt");
    std::string linhaSalva;
    while (std::getline(arquivoSalvo, linhaSalva))
    {
        assert(linhaSalva.find("moedas ") != 0);
    }
    arquivoSalvo.close();

    Gerenciadores::EstadoJogo carregado;
    assert(persistencia.carregarJogo(carregado));
    assert(carregado.nomeJogador == original.nomeJogador);
    assert(carregado.fase == original.fase);
    assert(
        carregado.sementeAleatoria == original.sementeAleatoria
    );
    assert(carregado.vidas == original.vidas);
    assert(carregado.pontos == original.pontos);
    assert(carregado.frutasColetadas == original.frutasColetadas);
    assert(carregado.checkpointAtivo);
    assert(carregado.objetos.size() == 2);
    assert(carregado.objetos[0] == caixa);
    assert(!carregado.objetos[0].ativo);
    assert(std::fabs(carregado.objetos[0].x - caixa.x) < 0.001f);
    assert(std::fabs(carregado.objetos[0].y - caixa.y) < 0.001f);
    assert(std::fabs(carregado.objetos[1].tempo - perigo.tempo) < 0.001f);
    assert(
        std::fabs(
            carregado.objetos[1].valorAdicional - perigo.valorAdicional
        ) < 0.001f
    );

    std::ofstream arquivoVersaoAnterior("savegame.txt", std::ios::trunc);
    arquivoVersaoAnterior
        << "versao 5\n"
        << "nome ANTERIOR\n"
        << "fase 2\n"
        << "semente 9876\n"
        << "vidas 1\n"
        << "pontos 35\n"
        << "frutas 3\n"
        << "checkpoint 0\n"
        << "jogador 200 300\n"
        << "ponto_checkpoint 100 200\n"
        << "objeto 1\n"
        << "perigo 0 50 60 1.25 1\n";
    arquivoVersaoAnterior.close();
    assert(persistencia.carregarJogo(carregado));
    assert(carregado.nomeJogador == "ANTERIOR");
    assert(carregado.sementeAleatoria == 9876);
    assert(carregado.objetos.size() == 1);
    assert(std::fabs(carregado.objetos[0].tempo - 1.25f) < 0.001f);
    assert(carregado.objetos[0].valorAdicional == 0.0f);

    std::ofstream arquivoLegado("savegame.txt", std::ios::trunc);
    arquivoLegado
        << "versao 3\n"
        << "nome LEGADO\n"
        << "fase 1\n"
        << "vidas 2\n"
        << "pontos 80\n"
        << "frutas 2\n"
        << "moedas 5\n"
        << "checkpoint 0\n"
        << "jogador 100 200\n"
        << "ponto_checkpoint 100 200\n"
        << "objeto 0\n";
    arquivoLegado.close();
    assert(persistencia.carregarJogo(carregado));
    assert(carregado.nomeJogador == "LEGADO");
    assert(carregado.pontos == 80);

    std::ofstream arquivoCorrompido("savegame.txt", std::ios::trunc);
    arquivoCorrompido << "versao 3\nnome INCOMPLETO\nfase 2\n";
    arquivoCorrompido.close();
    carregado.pontos = 999;
    assert(!persistencia.carregarJogo(carregado));
    assert(carregado.pontos == 999);

    unsigned int i;
    for (i = 0; i < 12; ++i)
    {
        assert(
            persistencia.salvarPontuacao(
                std::string("J") + static_cast<char>('A' + i),
                static_cast<int>(i * 10)
            )
        );
    }

    std::vector<Gerenciadores::RegistroRanking> ranking;
    assert(persistencia.carregarRanking(ranking));
    assert(ranking.size() == 10);
    assert(ranking[0].pontos == 110);
    assert(ranking[9].pontos == 20);

    std::ofstream arquivoEmpates("ranking.txt", std::ios::trunc);
    for (unsigned int indice = 0; indice < 12; ++indice)
    {
        arquivoEmpates
            << "J" << static_cast<char>('A' + indice) << ' '
            << (indice < 3 ? 100 : 100 - static_cast<int>(indice)) << '\n';
    }
    arquivoEmpates.close();

    assert(persistencia.carregarRanking(ranking));
    assert(ranking.size() == 10);
    assert(ranking[0].nome == "JA");
    assert(ranking[1].nome == "JB");
    assert(ranking[2].nome == "JC");

    assert(persistencia.salvarPontuacao("JD", 100));
    assert(persistencia.carregarRanking(ranking));
    assert(ranking[3].nome == "JD");

    std::remove("savegame.txt");
    std::remove("ranking.txt");
    return 0;
}
