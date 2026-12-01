#ifndef FASE1_UTILS_H
#define FASE1_UTILS_H

#include <SFML/Graphics.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace Fases
{
    namespace Fase1Detalhes
    {
        const float TAMANHO_TILE = 48.0f;
        const float LARGURA_INTERFACE = 960.0f;
        const float ALTURA_INTERFACE = 540.0f;
        const unsigned int LARGURA_NIVEL_TILES = 88;
        const unsigned int ALTURA_NIVEL_TILES = 14;
        const unsigned int LINHA_CHAO = 10;
        const float ESCALA_JANELA = 3.0f;
        const float DURACAO_QUADRO_FRUTA = 0.09f;
        const float DURACAO_QUADRO_CAIXA = 0.08f;
        const float ALCANCE_INIMIGO_MASK = 5.0f * TAMANHO_TILE;
        const float DISTANCIA_PARADA_INIMIGO = 68.0f;
        const float PI = 3.14159265358979323846f;
        const float VELOCIDADE_ANGULAR_PLATAFORMA = 0.75f;
        const unsigned int INIMIGO_MASK = 0;
        const unsigned int INIMIGO_ROSA = 1;
        const unsigned int INIMIGO_AZUL = 2;

        inline std::uint32_t gerarSementeAleatoria()
        {
            std::random_device fonte;
            return static_cast<std::uint32_t>(fonte());
        }

        inline unsigned int sortearQuantidade(
            std::mt19937& gerador,
            unsigned int minimo,
            unsigned int maximo
        )
        {
            if (minimo > maximo)
            {
                throw std::invalid_argument(
                    "O limite minimo nao pode exceder o maximo."
                );
            }
            std::uniform_int_distribution<unsigned int> distribuicao(
                minimo,
                maximo
            );
            return distribuicao(gerador);
        }

        inline void adicionarCandidatosDeColuna(
            std::vector<float>& candidatas,
            unsigned int inicio,
            unsigned int fim
        )
        {
            for (unsigned int coluna = inicio; coluna < fim; ++coluna)
            {
                candidatas.push_back(
                    (coluna + 0.25f) * TAMANHO_TILE
                );
                candidatas.push_back(
                    (coluna + 0.5f) * TAMANHO_TILE
                );
                candidatas.push_back(
                    (coluna + 0.75f) * TAMANHO_TILE
                );
            }
        }

        inline bool selecionarPosicoesOrdenadas(
            const std::vector<float>& candidatas,
            unsigned int quantidade,
            float distanciaMinima,
            std::vector<float>& selecionadas
        )
        {
            selecionadas.clear();
            for (std::size_t i = 0; i < candidatas.size(); ++i)
            {
                bool livre = true;
                for (std::size_t j = 0; j < selecionadas.size(); ++j)
                {
                    if (std::abs(candidatas[i] - selecionadas[j]) <
                        distanciaMinima)
                    {
                        livre = false;
                        break;
                    }
                }
                if (!livre)
                {
                    continue;
                }

                selecionadas.push_back(candidatas[i]);
                if (selecionadas.size() == quantidade)
                {
                    return true;
                }
            }
            return selecionadas.size() == quantidade;
        }

        inline bool sortearPosicoes(
            const std::vector<float>& candidatas,
            unsigned int quantidade,
            float distanciaMinima,
            const std::vector<float>& ocupadas,
            std::mt19937& gerador,
            std::vector<float>& selecionadas
        )
        {
            std::vector<float> livres;
            for (std::size_t i = 0; i < candidatas.size(); ++i)
            {
                bool livre = true;
                for (std::size_t j = 0; j < ocupadas.size(); ++j)
                {
                    if (std::abs(candidatas[i] - ocupadas[j]) <
                        distanciaMinima)
                    {
                        livre = false;
                        break;
                    }
                }
                if (livre)
                {
                    livres.push_back(candidatas[i]);
                }
            }

            selecionadas.clear();
            for (unsigned int tentativa = 0; tentativa < 16; ++tentativa)
            {
                std::vector<float> embaralhadas(livres);
                std::shuffle(
                    embaralhadas.begin(),
                    embaralhadas.end(),
                    gerador
                );
                if (selecionarPosicoesOrdenadas(
                        embaralhadas,
                        quantidade,
                        distanciaMinima,
                        selecionadas
                    ))
                {
                    return true;
                }
            }

            std::sort(livres.begin(), livres.end());
            return selecionarPosicoesOrdenadas(
                livres,
                quantidade,
                distanciaMinima,
                selecionadas
            );
        }

        inline sf::FloatRect limitesVisiveisCaixa(const sf::Sprite& sprite)
        {
            const sf::FloatRect limites = sprite.getGlobalBounds();
            return sf::FloatRect(
                limites.left + limites.width * (4.0f / 28.0f),
                limites.top + limites.height * (2.0f / 24.0f),
                limites.width * (20.0f / 28.0f),
                limites.height * (20.0f / 24.0f)
            );
        }

        inline void avancarQuadro(
            sf::Sprite& sprite,
            unsigned int& quadro,
            float& tempo,
            float tempoQuadro,
            float duracaoQuadro,
            unsigned int quantidadeQuadros,
            int larguraQuadro,
            int alturaQuadro
        )
        {
            tempo += tempoQuadro;
            while (tempo >= duracaoQuadro)
            {
                tempo -= duracaoQuadro;
                quadro = (quadro + 1) % quantidadeQuadros;
            }
            sprite.setTextureRect(
                sf::IntRect(
                    static_cast<int>(quadro) * larguraQuadro,
                    0,
                    larguraQuadro,
                    alturaQuadro
                )
            );
        }

        inline std::string numeroComoTexto(unsigned int valor)
        {
            std::ostringstream stream;
            stream << valor;
            return stream.str();
        }

        inline std::string numeroComZeros(unsigned int valor, unsigned int digitos)
        {
            std::string texto = numeroComoTexto(valor);
            if (texto.size() < digitos)
            {
                texto.insert(0, digitos - texto.size(), '0');
            }
            return texto;
        }

        inline sf::FloatRect limitesDeColisao(const sf::Sprite& sprite)
        {
            const sf::FloatRect limites = sprite.getGlobalBounds();
            const float margemX = limites.width * 0.16f;
            const float margemY = limites.height * 0.12f;
            return sf::FloatRect(
                limites.left + margemX,
                limites.top + margemY,
                limites.width - 2.0f * margemX,
                limites.height - margemY
            );
        }

        inline bool segmentoIntersecaRetangulo(
            const sf::Vector2f& inicio,
            const sf::Vector2f& fim,
            const sf::FloatRect& retangulo
        )
        {
            float inicioIntervalo = 0.0f;
            float fimIntervalo = 1.0f;
            const float deslocamentoX = fim.x - inicio.x;
            const float deslocamentoY = fim.y - inicio.y;

            if (std::abs(deslocamentoX) < 0.0001f)
            {
                if (inicio.x < retangulo.left ||
                    inicio.x > retangulo.left + retangulo.width)
                {
                    return false;
                }
            }
            else
            {
                float entrada =
                    (retangulo.left - inicio.x) / deslocamentoX;
                float saida =
                    (retangulo.left + retangulo.width - inicio.x) /
                    deslocamentoX;
                if (entrada > saida)
                {
                    std::swap(entrada, saida);
                }
                inicioIntervalo = std::max(inicioIntervalo, entrada);
                fimIntervalo = std::min(fimIntervalo, saida);
            }

            if (std::abs(deslocamentoY) < 0.0001f)
            {
                if (inicio.y < retangulo.top ||
                    inicio.y > retangulo.top + retangulo.height)
                {
                    return false;
                }
            }
            else
            {
                float entrada =
                    (retangulo.top - inicio.y) / deslocamentoY;
                float saida =
                    (retangulo.top + retangulo.height - inicio.y) /
                    deslocamentoY;
                if (entrada > saida)
                {
                    std::swap(entrada, saida);
                }
                inicioIntervalo = std::max(inicioIntervalo, entrada);
                fimIntervalo = std::min(fimIntervalo, saida);
            }

            return inicioIntervalo <= fimIntervalo;
        }

        inline bool shurikenAtingeRetangulo(
            const sf::FloatRect& limitesAnteriores,
            const sf::FloatRect& limitesAtuais,
            const sf::FloatRect& alvo
        )
        {
            const float metadeLargura =
                std::min(limitesAnteriores.width, limitesAtuais.width) * 0.3f;
            const float metadeAltura =
                std::min(limitesAnteriores.height, limitesAtuais.height) * 0.3f;
            const sf::Vector2f centroAnterior(
                limitesAnteriores.left + limitesAnteriores.width * 0.5f,
                limitesAnteriores.top + limitesAnteriores.height * 0.5f
            );
            const sf::Vector2f centroAtual(
                limitesAtuais.left + limitesAtuais.width * 0.5f,
                limitesAtuais.top + limitesAtuais.height * 0.5f
            );
            const sf::FloatRect alvoExpandido(
                alvo.left - metadeLargura,
                alvo.top - metadeAltura,
                alvo.width + 2.0f * metadeLargura,
                alvo.height + 2.0f * metadeAltura
            );

            return segmentoIntersecaRetangulo(
                centroAnterior,
                centroAtual,
                alvoExpandido
            );
        }
    }
}

#endif
