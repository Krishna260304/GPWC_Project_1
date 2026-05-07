#include <SFML/Graphics.hpp>
using namespace sf;

class Car
{
protected:
    Sprite sprite;
    Texture texture;
    float speed = 0.0f;

public:

    void update(Time &dt)
    {
        (void)dt;
    }

    const Sprite &getSprite() const
    {
        return sprite;
    }

    FloatRect getBounds() const
    {
        return sprite.getGlobalBounds();
    }
};
