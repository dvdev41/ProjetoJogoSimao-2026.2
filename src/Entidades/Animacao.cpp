#include "Entidades/Animacao.h"

#include <stdexcept>

namespace Entidades
{
    Animacao::Animacao()
        : quantidadeQuadros_(1),
          quadroAtual_(0),
          duracaoQuadro_(0.1f),
          tempoAcumulado_(0.0f)
    {
    }

    void Animacao::configurar(
        unsigned int quantidadeQuadros,
        float duracaoQuadro
    )
    {
        if (quantidadeQuadros == 0 || !(duracaoQuadro > 0.0f))
        {
            throw std::invalid_argument(
                "A animacao precisa de quadros e duracao positivos."
            );
        }

        quantidadeQuadros_ = quantidadeQuadros;
        duracaoQuadro_ = duracaoQuadro;
        reiniciar();
    }

    void Animacao::reiniciar()
    {
        quadroAtual_ = 0;
        tempoAcumulado_ = 0.0f;
    }

    void Animacao::atualizar(float tempoQuadro)
    {
        if (tempoQuadro <= 0.0f || quantidadeQuadros_ <= 1)
        {
            return;
        }

        tempoAcumulado_ += tempoQuadro;
        while (tempoAcumulado_ >= duracaoQuadro_)
        {
            tempoAcumulado_ -= duracaoQuadro_;
            quadroAtual_ = (quadroAtual_ + 1) % quantidadeQuadros_;
        }
    }

    unsigned int Animacao::getQuadroAtual() const
    {
        return quadroAtual_;
    }
}
