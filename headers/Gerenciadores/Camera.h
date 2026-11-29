#ifndef CAMERA_H
#define CAMERA_H

#include <SFML/Graphics/View.hpp>
#include <SFML/Graphics/Rect.hpp>

#include <vector>

namespace Gerenciadores
{
    class Camera
    {
    private:
        sf::View vista_;
        float x_;

    public:
        Camera();

        void atualizar(
            const std::vector<sf::FloatRect>& alvos,
            float larguraNivel,
            float larguraVista,
            float alturaVista
        );

        const sf::View& getVista() const;
        float getX() const;
    };
}

#endif
