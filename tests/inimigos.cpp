#include "Entidades/Personagens/Inimigo.h"

#include <cassert>
#include <memory>
#include <string>

int main()
{
    std::unique_ptr<Entidades::Personagens::Inimigo> maskDude(
        new Entidades::Personagens::InimigoMaskDude(120.0f)
    );
    assert(
        dynamic_cast<Entidades::Personagens::InimigoMaskDude*>(
            maskDude.get()
        ) != 0
    );
    assert(!maskDude->ehChefe());
    assert(maskDude->getTipo() == Entidades::Personagens::TipoMaskDude);
    assert(maskDude->getVidas() == 3);
    assert(!maskDude->receberAcerto());
    assert(!maskDude->receberAcerto());
    assert(maskDude->receberAcerto());
    assert(!maskDude->receberAcerto());

    std::unique_ptr<Entidades::Personagens::Inimigo> pinkMan(
        new Entidades::Personagens::ChefePinkMan(240.0f, 1)
    );
    assert(pinkMan->ehChefe());
    assert(pinkMan->fase == 1);
    assert(pinkMan->getVidasMaximas() == 7);
    assert(pinkMan->getVidas() == 7);

    std::unique_ptr<Entidades::Personagens::Inimigo> virtualGuy(
        new Entidades::Personagens::ChefeVirtualGuy(360.0f, 2)
    );
    assert(
        virtualGuy->getTipo() == Entidades::Personagens::TipoVirtualGuy
    );
    assert(virtualGuy->podePular);
    assert(virtualGuy->getVidasMaximas() == 9);

    pinkMan->definirPosicao(sf::Vector2f(300.0f, 180.0f));
    assert(pinkMan->sprite.getPosition().x == 300.0f);
    assert(pinkMan->sprite.getPosition().y == 180.0f);
    pinkMan->salvar();
    assert(pinkMan->getDadosBuffer().find("1 1 7 300") == 0);

    return 0;
}
