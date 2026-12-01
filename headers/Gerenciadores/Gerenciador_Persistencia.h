#ifndef GERENCIADOR_PERSISTENCIA_H
#define GERENCIADOR_PERSISTENCIA_H

#include <iosfwd>
#include <string>
#include <vector>

namespace Gerenciadores
{
    struct PosicaoObjeto
    {
        std::string tipo;
        unsigned int indice;
        float x;
        float y;
        float tempo;
        float valorAdicional;
        bool ativo;

        PosicaoObjeto()
            : tipo(),
              indice(0),
              x(0.0f),
              y(0.0f),
              tempo(0.0f),
              valorAdicional(0.0f),
              ativo(false)
        {
        }

        bool operator==(const PosicaoObjeto& outro) const;
    };

    struct EstadoJogo
    {
        std::string nomeJogador;
        unsigned int fase;
        unsigned int sementeAleatoria;
        unsigned int vidas;
        int pontos;
        unsigned int frutasColetadas;
        bool checkpointAtivo;
        float jogadorX;
        float jogadorY;
        float checkpointX;
        float checkpointY;
        std::vector<PosicaoObjeto> objetos;

        EstadoJogo()
            : nomeJogador(),
              fase(1),
              sementeAleatoria(0),
              vidas(0),
              pontos(0),
              frutasColetadas(0),
              checkpointAtivo(false),
              jogadorX(0.0f),
              jogadorY(0.0f),
              checkpointX(0.0f),
              checkpointY(0.0f),
              objetos()
        {
        }
    };

    struct RegistroRanking
    {
        std::string nome;
        int pontos;

        RegistroRanking()
            : nome(),
              pontos(0)
        {
        }
    };

    std::ostream& operator<<(std::ostream& saida, const PosicaoObjeto& objeto);
    std::ostream& operator<<(std::ostream& saida, const RegistroRanking& registro);

    class Gerenciador_Persistencia
    {
    public:
        bool salvarJogo(const EstadoJogo& estado) const;
        bool carregarJogo(EstadoJogo& estado) const;
        bool salvarPontuacao(const std::string& nome, int pontos) const;
        bool carregarRanking(std::vector<RegistroRanking>& ranking) const;

    private:
        std::string caminhoJogo() const;
        std::string caminhoRanking() const;
    };
}

#endif
