#include "Car.hpp"

class PlayerCar : public Car
{
public:
    PlayerCar()
    {
        if (texture.loadFromFile("Graphics/WhiteCar.png"))
        {
            sprite.setTexture(texture);
            sprite.setScale(0.8f, 0.8f);
            sprite.setPosition(375.0f, 450.0f);
            speed = 400.0f;
        }
    }

    void update(float dt)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        {
            sprite.move(-speed * dt, 0.0f);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        {
            sprite.move(speed * dt, 0.0f);
        }

        if (sprite.getPosition().x < 150.0f)
        {
            sprite.setPosition(150.0f, sprite.getPosition().y);
        }
        if (sprite.getPosition().x > 580.0f)
        {
            sprite.setPosition(580.0f, sprite.getPosition().y);
        }
    }

    void reset()
    {
        sprite.setPosition(375.0f, 450.0f);
    }
};
