#include "Fases/Fase1.h"
#include "Fase1_Utils.h"

#include "Gerenciadores/Gerenciador_Grafico.h"

namespace Fases
{
    using namespace Fase1Detalhes;

void Fase1::atualizarRanking()
{
    persistencia_.carregarRanking(ranking_);
}

bool Fase1::salvarJogo()
{
    Gerenciadores::EstadoJogo estado;
    estado.nomeJogador = nomeJogador_.empty() ? "JOGADOR" : nomeJogador_;
    estado.fase = faseSelecionada_;
    estado.sementeAleatoria = sementeAleatoria_;
    estado.vidas = static_cast<unsigned int>(sapoNinja_.getVidas());
    estado.pontos = sapoNinja_.getPontos();
    estado.frutasColetadas = frutasColetadas_;
    estado.checkpointAtivo = checkpointAtivo_;
    estado.jogadorX = sapoNinja_.getPosicao().x;
    estado.jogadorY = sapoNinja_.getPosicao().y;
    estado.checkpointX = pontoCheckpoint_.x;
    estado.checkpointY = pontoCheckpoint_.y;

    for (std::size_t i = 0; i < caixas_.size(); ++i)
    {
        Gerenciadores::PosicaoObjeto objeto;
        objeto.tipo = "caixa";
        objeto.indice = static_cast<unsigned int>(i);
        objeto.x = caixas_[i].sprite.getPosition().x;
        objeto.y = caixas_[i].sprite.getPosition().y;
        objeto.ativo = caixas_[i].ativa;
        estado.objetos.push_back(objeto);
    }
    for (std::size_t i = 0; i < frutas_.size(); ++i)
    {
        Gerenciadores::PosicaoObjeto objeto;
        objeto.tipo = "fruta";
        objeto.indice = static_cast<unsigned int>(i);
        objeto.x = frutas_[i].sprite.getPosition().x;
        objeto.y = frutas_[i].sprite.getPosition().y;
        objeto.ativo = frutas_[i].ativa;
        estado.objetos.push_back(objeto);
    }
    for (std::size_t i = 0; i < perigos_.size(); ++i)
    {
        Gerenciadores::PosicaoObjeto objeto;
        objeto.tipo = "perigo";
        objeto.indice = static_cast<unsigned int>(i);
        objeto.x = perigos_[i].sprite.getPosition().x;
        objeto.y = perigos_[i].sprite.getPosition().y;
        objeto.tempo = perigos_[i].tempoBalanco;
        objeto.ativo = true;
        estado.objetos.push_back(objeto);
    }
    for (std::size_t i = 0; i < inimigos_.size(); ++i)
    {
        Gerenciadores::PosicaoObjeto objeto;
        objeto.tipo = "inimigo";
        objeto.indice = static_cast<unsigned int>(i);
        objeto.x = inimigos_[i]->sprite.getPosition().x;
        objeto.y = inimigos_[i]->sprite.getPosition().y;
        objeto.tempo = static_cast<float>(inimigos_[i]->getVidas());
        objeto.ativo = inimigos_[i]->ativo;
        estado.objetos.push_back(objeto);
    }
    for (std::size_t i = 0; i < 12; ++i)
    {
        const Shuriken& shuriken = shurikens_[i];
        if (!shuriken.ativo)
        {
            continue;
        }
        Gerenciadores::PosicaoObjeto objeto;
        objeto.tipo = shuriken.doJogador
            ? "shuriken_jogador"
            : "shuriken_inimigo";
        objeto.indice = static_cast<unsigned int>(i);
        objeto.x = shuriken.sprite.getPosition().x;
        objeto.y = shuriken.sprite.getPosition().y;
        objeto.tempo = shuriken.velocidadeX;
        objeto.valorAdicional = shuriken.velocidadeY;
        objeto.ativo = true;
        estado.objetos.push_back(objeto);
    }
    for (std::size_t i = 0; i < plataformasMoveis_.size(); ++i)
    {
        const PlataformaMovel& plataforma = plataformasMoveis_[i];
        Gerenciadores::PosicaoObjeto objeto;
        objeto.tipo = plataforma.circular
            ? "plataforma_circular"
            : "plataforma_linear";
        objeto.indice = static_cast<unsigned int>(i);
        objeto.x = plataforma.sprite.getPosition().x;
        objeto.y = plataforma.sprite.getPosition().y;
        objeto.tempo = plataforma.circular
            ? plataforma.angulo
            : plataforma.velocidadeX;
        objeto.ativo = true;
        estado.objetos.push_back(objeto);
    }

    return persistencia_.salvarJogo(estado);
}

bool Fase1::carregarJogo()
{
    Gerenciadores::EstadoJogo estado;
    if (!persistencia_.carregarJogo(estado))
    {
        return false;
    }

    nomeJogador_ = estado.nomeJogador.empty() ? "JOGADOR" : estado.nomeJogador;
    faseSelecionada_ = estado.fase == 2 ? 2 : 1;
    sementeAleatoria_ = estado.sementeAleatoria;
    construirFase();
    reiniciarFase();
    sapoNinja_.setVidas(static_cast<int>(estado.vidas));
    sapoNinja_.setPontos(estado.pontos);
    frutasColetadas_ = estado.frutasColetadas;
    checkpointAtivo_ = estado.checkpointAtivo;
    pontoCheckpoint_ = sf::Vector2f(estado.checkpointX, estado.checkpointY);
    sapoNinja_.reiniciar(estado.jogadorX, estado.jogadorY);
    tempoInvulneravel_ = 0.0f;

    for (std::size_t i = 0; i < estado.objetos.size(); ++i)
    {
        const Gerenciadores::PosicaoObjeto& objeto = estado.objetos[i];
        if (objeto.tipo == "caixa" && objeto.indice < caixas_.size())
        {
            Caixa& caixa = caixas_[objeto.indice];
            caixa.ativa = objeto.ativo;
            caixa.quebrando = false;
            caixa.sprite.setPosition(objeto.x, objeto.y);
        }
        else if (objeto.tipo == "fruta" && objeto.indice < frutas_.size())
        {
            Fruta& fruta = frutas_[objeto.indice];
            fruta.ativa = objeto.ativo;
            fruta.sprite.setPosition(objeto.x, objeto.y);
        }
        else if (objeto.tipo == "perigo" && objeto.indice < perigos_.size())
        {
            Perigo& perigo = perigos_[objeto.indice];
            perigo.tempoBalanco = objeto.tempo;
            perigo.sprite.setPosition(objeto.x, objeto.y);
            const sf::FloatRect limites = perigo.sprite.getGlobalBounds();
            const float margemX = limites.width * 0.16f;
            const float margemY = limites.height * 0.14f;
            perigo.limites = sf::FloatRect(
                limites.left + margemX,
                limites.top + margemY,
                limites.width - 2.0f * margemX,
                limites.height - 2.0f * margemY
            );
        }
        else if (objeto.tipo == "inimigo" && objeto.indice < inimigos_.size())
        {
            Entidades::Personagens::Inimigo& inimigo =
                *inimigos_[objeto.indice];
            if (objeto.tempo < 0.0f ||
                objeto.tempo > inimigo.getVidasMaximas() ||
                objeto.tempo != static_cast<float>(
                    static_cast<unsigned int>(objeto.tempo)
                ))
            {
                return false;
            }
            inimigo.setVidas(static_cast<int>(objeto.tempo));
            inimigo.ativo = objeto.ativo;
            inimigo.definirPosicao(sf::Vector2f(objeto.x, objeto.y));
        }
        else if ((objeto.tipo == "shuriken_jogador" ||
                  objeto.tipo == "shuriken_inimigo") &&
                 objeto.indice < 12)
        {
            Shuriken& shuriken = shurikens_[objeto.indice];
            shuriken.ativo = objeto.ativo;
            shuriken.doJogador = objeto.tipo == "shuriken_jogador";
            shuriken.velocidadeX = objeto.tempo;
            shuriken.velocidadeY = objeto.valorAdicional;
            shuriken.sprite.setPosition(objeto.x, objeto.y);
        }
        else if ((objeto.tipo == "plataforma_circular" ||
                  objeto.tipo == "plataforma_linear") &&
                 objeto.indice < plataformasMoveis_.size())
        {
            PlataformaMovel& plataforma =
                plataformasMoveis_[objeto.indice];
            plataforma.sprite.setPosition(objeto.x, objeto.y);
            if (objeto.tipo == "plataforma_circular")
            {
                plataforma.angulo = objeto.tempo;
            }
            else
            {
                plataforma.velocidadeX = objeto.tempo;
            }
        }
    }

    if (checkpointAtivo_)
    {
        checkpoint_.setTexture(texturaCheckpointAtivo_, true);
        checkpoint_.setTextureRect(sf::IntRect(0, 0, 64, 64));
    }
    atualizarCamera();
    return true;
}
}
