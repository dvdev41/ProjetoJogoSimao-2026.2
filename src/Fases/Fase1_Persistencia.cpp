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
