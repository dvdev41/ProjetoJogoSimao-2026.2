#include "Gerenciadores/Camera.h"

#include <algorithm>
#include <stdexcept>

namespace Gerenciadores
{
    Camera::Camera()
        : vista_(),
          x_(0.0f)
    {
    }

    void Camera::atualizar(
        const std::vector<sf::FloatRect>& alvos,
        float larguraNivel,
        float larguraVista,
        float alturaVista
    )
    {
        if (larguraVista <= 0.0f || alturaVista <= 0.0f)
        {
            throw std::invalid_argument(
                "A camera precisa de dimensoes de vista positivas."
            );
        }

        float centroAlvos = larguraVista * 0.5f;
        if (!alvos.empty())
        {
            float limiteEsquerdo = alvos[0].left;
            float limiteDireito = alvos[0].left + alvos[0].width;
            for (std::size_t i = 1; i < alvos.size(); ++i)
            {
                limiteEsquerdo = std::min(limiteEsquerdo, alvos[i].left);
                limiteDireito = std::max(
                    limiteDireito,
                    alvos[i].left + alvos[i].width
                );
            }
            centroAlvos = (limiteEsquerdo + limiteDireito) * 0.5f;
        }

        const float deslocamentoMaximo =
            std::max(0.0f, larguraNivel - larguraVista);
        x_ = std::max(
            0.0f,
            std::min(
                centroAlvos - larguraVista * 0.4f,
                deslocamentoMaximo
            )
        );
        vista_.reset(sf::FloatRect(x_, 0.0f, larguraVista, alturaVista));
    }

    const sf::View& Camera::getVista() const
    {
        return vista_;
    }

    float Camera::getX() const
    {
        return x_;
    }
}
