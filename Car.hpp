#include <SFML/Graphics.hpp>

class Car
{
protected:
    sf::Sprite sprite;
    sf::Texture texture;
    float speed = 0.0f;

public:

    void update(float dt)
    {
        (void)dt;
    }

    const sf::Sprite &getSprite() const
    {
        return sprite;
    }

    sf::FloatRect getBounds() const
    {
        return sprite.getGlobalBounds();
    }
};
