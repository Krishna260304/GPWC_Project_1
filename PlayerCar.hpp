#include "Car.hpp"

using namespace sf;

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

    void update(Time &dt)
    {
        if (Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A))
        {
            float x = sprite.getPosition().x;
            float y = sprite.getPosition().y;
            x = x - (speed * dt.asSeconds());
            sprite.setPosition(x, y);
        }
        if (Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D))
        {
            float x = sprite.getPosition().x;
            float y = sprite.getPosition().y;
            x = x + (speed * dt.asSeconds());
            sprite.setPosition(x, y);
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
