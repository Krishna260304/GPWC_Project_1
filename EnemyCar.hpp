#include <SFML/Graphics.hpp>
#include <string>
#include <utility>

using namespace sf;

class EnemyCar
{
private:
    Sprite sprite;
    Texture texture;
    RectangleShape fallbackShape;
    float speed;
    bool useTexture;

    void rebindTexture()
    {
        if (useTexture)
        {
            sprite.setTexture(texture, true);
        }
    }

public:
    EnemyCar(float startX, float startSpeed, const std::string &texturePath)
        : speed(startSpeed), useTexture(false)
    {

        useTexture = texture.loadFromFile(texturePath);

        if (useTexture)
        {
            sprite.setTexture(texture);
            sprite.setScale(0.8f, 0.8f);
            sprite.setPosition(startX, -150.0f);
        }
        else
        {
            fallbackShape.setSize(Vector2f(40.0f, 80.0f));
            fallbackShape.setPosition(startX, -150.0f);

            if (texturePath.find("Red") != std::string::npos)
            {
                fallbackShape.setFillColor(Color::Red);
            }
            else if (texturePath.find("Yellow") != std::string::npos)
            {
                fallbackShape.setFillColor(Color::Yellow);
            }
            else
            {
                fallbackShape.setFillColor(Color::White);
            }
        }
    }

    EnemyCar(const EnemyCar &other)
        : sprite(other.sprite),
          texture(other.texture),
          fallbackShape(other.fallbackShape),
          speed(other.speed),
          useTexture(other.useTexture)
    {
        rebindTexture();
    }

    EnemyCar &operator=(const EnemyCar &other)
    {
        if (this != &other)
        {
            sprite = other.sprite;
            texture = other.texture;
            fallbackShape = other.fallbackShape;
            speed = other.speed;
            useTexture = other.useTexture;
            rebindTexture();
        }
        return *this;
    }

    EnemyCar(EnemyCar &&other) noexcept
        : sprite(std::move(other.sprite)),
          texture(std::move(other.texture)),
          fallbackShape(std::move(other.fallbackShape)),
          speed(other.speed),
          useTexture(other.useTexture)
    {
        rebindTexture();
    }

    EnemyCar &operator=(EnemyCar &&other) noexcept
    {
        if (this != &other)
        {
            sprite = std::move(other.sprite);
            texture = std::move(other.texture);
            fallbackShape = std::move(other.fallbackShape);
            speed = other.speed;
            useTexture = other.useTexture;
            rebindTexture();
        }
        return *this;
    }

    void update(Time &dt)
    {
        if (useTexture)
        {
            float x = sprite.getPosition().x;
            float y = sprite.getPosition().y;
            y = y + (speed * dt.asSeconds());
            sprite.setPosition(x, y);
        }
        else
        {
            float x = fallbackShape.getPosition().x;
            float y = fallbackShape.getPosition().y;
            y = y + (speed * dt.asSeconds());
            fallbackShape.setPosition(x, y);
        }
    }

    bool isOffScreen()
    {
        if (useTexture)
        {
            return sprite.getPosition().y > 650.0f;
        }
        else
        {
            return fallbackShape.getPosition().y > 650.0f;
        }
    }

    const Sprite &getSprite() const
    {
        return sprite;
    }

    const RectangleShape &getFallbackShape() const
    {
        return fallbackShape;
    }

    bool isUsingTexture() const
    {
        return useTexture;
    }

    FloatRect getBounds() const
    {
        if (useTexture)
        {
            return sprite.getGlobalBounds();
        }
        else
        {
            return fallbackShape.getGlobalBounds();
        }
    }

    Vector2f getPosition() const
    {
        if (useTexture)
        {
            return sprite.getPosition();
        }
        else
        {
            return fallbackShape.getPosition();
        }
    }
};
