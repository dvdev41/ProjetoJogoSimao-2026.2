#include "Gerenciadores/Gerenciador_Persistencia.h"

#include <algorithm>
#include <fstream>
#include <limits>
#include <sstream>

namespace Gerenciadores
{
    namespace
    {
        const unsigned int VERSAO_ARQUIVO_JOGO = 6;
        const std::size_t LIMITE_OBJETOS = 10000;

        bool numeroValido(float valor)
        {
            const float limite = std::numeric_limits<float>::max();
            return valor == valor && valor <= limite && valor >= -limite;
        }

        bool estadoValido(const EstadoJogo& estado)
        {
            if (estado.nomeJogador.empty() ||
                (estado.fase != 1 && estado.fase != 2) ||
                estado.vidas > 99 ||
                !numeroValido(estado.jogadorX) ||
                !numeroValido(estado.jogadorY) ||
                !numeroValido(estado.checkpointX) ||
                !numeroValido(estado.checkpointY) ||
                estado.objetos.size() > LIMITE_OBJETOS)
            {
                return false;
            }

            for (std::size_t i = 0; i < estado.objetos.size(); ++i)
            {
                if (estado.objetos[i].tipo.empty() ||
                    !numeroValido(estado.objetos[i].x) ||
                    !numeroValido(estado.objetos[i].y) ||
                    !numeroValido(estado.objetos[i].tempo) ||
                    !numeroValido(estado.objetos[i].valorAdicional))
                {
                    return false;
                }
            }
            return true;
        }

        void normalizarRanking(std::vector<RegistroRanking>& ranking)
        {
            std::stable_sort(
                ranking.begin(),
                ranking.end(),
                [](const RegistroRanking& primeiro,
                   const RegistroRanking& segundo)
                {
                    return primeiro.pontos > segundo.pontos;
                }
            );
            if (ranking.size() > 10)
            {
                ranking.resize(10);
            }
        }

        bool lerEstadoJogo(std::istream& arquivo, EstadoJogo& estado)
        {
            EstadoJogo carregado;
            std::string chave;
            std::size_t quantidadeObjetos = 0;
            bool encontrouVersao = false;
            unsigned int versao = 0;
            bool encontrouNome = false;
            bool encontrouFase = false;
            bool encontrouSemente = false;
            bool encontrouVidas = false;
            bool encontrouPontos = false;
            bool encontrouFrutas = false;
            bool encontrouMoedas = false;
            bool encontrouCheckpoint = false;
            bool encontrouJogador = false;
            bool encontrouPontoCheckpoint = false;
            bool encontrouObjetos = false;
            while (arquivo >> chave)
            {
                if (chave == "versao")
                {
                    if (encontrouVersao)
                    {
                        return false;
                    }
                    arquivo >> versao;
                    if (versao == 0 || versao > VERSAO_ARQUIVO_JOGO)
                    {
                        return false;
                    }
                    encontrouVersao = true;
                }
                else if (chave == "nome")
                {
                    arquivo >> carregado.nomeJogador;
                    encontrouNome = true;
                }
                else if (chave == "fase")
                {
                    arquivo >> carregado.fase;
                    encontrouFase = true;
                }
                else if (chave == "semente")
                {
                    if (encontrouSemente)
                    {
                        return false;
                    }
                    arquivo >> carregado.sementeAleatoria;
                    encontrouSemente = true;
                }
                else if (chave == "vidas")
                {
                    arquivo >> carregado.vidas;
                    encontrouVidas = true;
                }
                else if (chave == "pontos")
                {
                    arquivo >> carregado.pontos;
                    encontrouPontos = true;
                }
                else if (chave == "frutas")
                {
                    arquivo >> carregado.frutasColetadas;
                    encontrouFrutas = true;
                }
                else if (chave == "moedas")
                {
                    unsigned int moedasAntigas = 0;
                    arquivo >> moedasAntigas;
                    encontrouMoedas = true;
                }
                else if (chave == "checkpoint")
                {
                    unsigned int ativo = 0;
                    arquivo >> ativo;
                    if (ativo > 1)
                    {
                        return false;
                    }
                    carregado.checkpointAtivo = ativo != 0;
                    encontrouCheckpoint = true;
                }
                else if (chave == "jogador")
                {
                    arquivo >> carregado.jogadorX >> carregado.jogadorY;
                    encontrouJogador = true;
                }
                else if (chave == "ponto_checkpoint")
                {
                    arquivo >> carregado.checkpointX >> carregado.checkpointY;
                    encontrouPontoCheckpoint = true;
                }
                else if (chave == "objeto")
                {
                    if (encontrouObjetos)
                    {
                        return false;
                    }
                    arquivo >> quantidadeObjetos;
                    if (quantidadeObjetos > LIMITE_OBJETOS)
                    {
                        return false;
                    }
                    carregado.objetos.reserve(quantidadeObjetos);
                    for (std::size_t i = 0; i < quantidadeObjetos; ++i)
                    {
                        PosicaoObjeto objeto;
                        unsigned int ativo = 0;
                        arquivo >> objeto.tipo >> objeto.indice >> objeto.x
                                >> objeto.y;
                        if (versao >= 2)
                        {
                            arquivo >> objeto.tempo;
                        }
                        if (versao >= 6)
                        {
                            arquivo >> objeto.valorAdicional;
                        }
                        arquivo >> ativo;
                        if (!arquivo || ativo > 1)
                        {
                            return false;
                        }
                        objeto.ativo = ativo != 0;
                        carregado.objetos.push_back(objeto);
                    }
                    encontrouObjetos = true;
                }
                else
                {
                    return false;
                }

                if (!arquivo)
                {
                    return false;
                }
            }

            if (!arquivo.eof() ||
                !encontrouNome ||
                !encontrouFase ||
                (versao >= 5 && !encontrouSemente) ||
                !encontrouVidas ||
                !encontrouPontos ||
                !encontrouFrutas ||
                (versao == 3 && !encontrouMoedas) ||
                !encontrouCheckpoint ||
                !encontrouJogador ||
                !encontrouPontoCheckpoint ||
                !encontrouObjetos ||
                !estadoValido(carregado))
            {
                return false;
            }

            estado = carregado;
            return true;
        }

    }

    bool PosicaoObjeto::operator==(const PosicaoObjeto& outro) const
    {
        return tipo == outro.tipo && indice == outro.indice;
    }

    std::ostream& operator<<(std::ostream& saida, const PosicaoObjeto& objeto)
    {
        saida << objeto.tipo << ' ' << objeto.indice << ' '
              << objeto.x << ' ' << objeto.y << ' ' << objeto.tempo << ' '
              << objeto.valorAdicional << ' ' << (objeto.ativo ? 1 : 0);
        return saida;
    }

    std::ostream& operator<<(
        std::ostream& saida,
        const RegistroRanking& registro
    )
    {
        saida << registro.nome << ' ' << registro.pontos;
        return saida;
    }

    std::string Gerenciador_Persistencia::caminhoJogo() const
    {
        return "savegame.txt";
    }

    std::string Gerenciador_Persistencia::caminhoRanking() const
    {
        return "ranking.txt";
    }

    bool Gerenciador_Persistencia::salvarJogo(const EstadoJogo& estado) const
    {
        if (!estadoValido(estado))
        {
            return false;
        }

        std::ofstream arquivo(caminhoJogo().c_str(), std::ios::trunc);
        if (!arquivo)
        {
            return false;
        }

        arquivo << "versao " << VERSAO_ARQUIVO_JOGO << '\n';
        arquivo << "nome " << estado.nomeJogador << '\n';
        arquivo << "fase " << estado.fase << '\n';
        arquivo << "semente " << estado.sementeAleatoria << '\n';
        arquivo << "vidas " << estado.vidas << '\n';
        arquivo << "pontos " << estado.pontos << '\n';
        arquivo << "frutas " << estado.frutasColetadas << '\n';
        arquivo << "checkpoint " << (estado.checkpointAtivo ? 1 : 0) << '\n';
        arquivo << "jogador " << estado.jogadorX << ' ' << estado.jogadorY << '\n';
        arquivo << "ponto_checkpoint " << estado.checkpointX << ' '
                << estado.checkpointY << '\n';
        arquivo << "objeto " << estado.objetos.size() << '\n';
        for (std::size_t i = 0; i < estado.objetos.size(); ++i)
        {
            arquivo << estado.objetos[i] << '\n';
        }
        arquivo.flush();
        return arquivo.good();
    }

    bool Gerenciador_Persistencia::carregarJogo(EstadoJogo& estado) const
    {
        std::ifstream arquivo(caminhoJogo().c_str());
        if (!arquivo)
        {
            return false;
        }
        return lerEstadoJogo(arquivo, estado);
    }

    bool Gerenciador_Persistencia::salvarPontuacao(
        const std::string& nome,
        int pontos
    ) const
    {
        std::vector<RegistroRanking> registros;
        carregarRanking(registros);
        RegistroRanking novoRegistro;
        novoRegistro.nome = nome.empty() ? "JOGADOR" : nome;
        novoRegistro.pontos = pontos;
        registros.push_back(novoRegistro);
        normalizarRanking(registros);

        std::ofstream arquivo(caminhoRanking().c_str(), std::ios::trunc);
        if (!arquivo)
        {
            return false;
        }
        for (std::size_t i = 0; i < registros.size(); ++i)
        {
            arquivo << registros[i] << '\n';
        }
        arquivo.flush();
        return arquivo.good();
    }

    bool Gerenciador_Persistencia::carregarRanking(
        std::vector<RegistroRanking>& ranking
    ) const
    {
        ranking.clear();
        std::ifstream arquivo(caminhoRanking().c_str());
        if (!arquivo)
        {
            return false;
        }

        std::string linha;
        while (std::getline(arquivo, linha))
        {
            if (linha.empty())
            {
                continue;
            }

            std::istringstream entrada(linha);
            RegistroRanking registro;
            std::string campoExtra;
            if (!(entrada >> registro.nome >> registro.pontos) ||
                (entrada >> campoExtra))
            {
                ranking.clear();
                return false;
            }
            ranking.push_back(registro);
        }
        if (!arquivo.eof())
        {
            ranking.clear();
            return false;
        }

        normalizarRanking(ranking);
        return true;
    }
}
