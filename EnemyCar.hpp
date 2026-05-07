#include <SFML/Graphics.hpp>
#include <string>
#include <utility>

class EnemyCar {
private:
    sf::Sprite sprite;
    sf::Texture texture;
    sf::RectangleShape fallbackShape;
    float speed;
    bool useTexture;

    void rebindTexture() {
        if (useTexture) {
            sprite.setTexture(texture, true);
        }
    }

public:
    EnemyCar(float startX, float startSpeed, const std::string& texturePath) 
        : speed(startSpeed), useTexture(false) {
        
        useTexture = texture.loadFromFile(texturePath);
        
        if (useTexture) {
            sprite.setTexture(texture);
            sprite.setScale(0.8f, 0.8f);
            sprite.setPosition(startX, -150.0f);
        } else {
            fallbackShape.setSize(sf::Vector2f(40.0f, 80.0f));
            fallbackShape.setPosition(startX, -150.0f);
            
            if (texturePath.find("Red") != std::string::npos) {
                fallbackShape.setFillColor(sf::Color::Red);
            } else if (texturePath.find("Yellow") != std::string::npos) {
                fallbackShape.setFillColor(sf::Color::Yellow);
            } else {
                fallbackShape.setFillColor(sf::Color::White);
            }
        }
    }

    EnemyCar(const EnemyCar& other)
        : sprite(other.sprite),
          texture(other.texture),
          fallbackShape(other.fallbackShape),
          speed(other.speed),
          useTexture(other.useTexture) {
        rebindTexture();
    }

    EnemyCar& operator=(const EnemyCar& other) {
        if (this != &other) {
            sprite = other.sprite;
            texture = other.texture;
            fallbackShape = other.fallbackShape;
            speed = other.speed;
            useTexture = other.useTexture;
            rebindTexture();
        }
        return *this;
    }

    EnemyCar(EnemyCar&& other) noexcept
        : sprite(std::move(other.sprite)),
          texture(std::move(other.texture)),
          fallbackShape(std::move(other.fallbackShape)),
          speed(other.speed),
          useTexture(other.useTexture) {
        rebindTexture();
    }

    EnemyCar& operator=(EnemyCar&& other) noexcept {
        if (this != &other) {
            sprite = std::move(other.sprite);
            texture = std::move(other.texture);
            fallbackShape = std::move(other.fallbackShape);
            speed = other.speed;
            useTexture = other.useTexture;
            rebindTexture();
        }
        return *this;
    }

    void update(float dt) {
        if (useTexture) {
            sprite.move(0.0f, speed * dt);
        } else {
            fallbackShape.move(0.0f, speed * dt);
        }
    }

    bool isOffScreen() {
        if (useTexture) {
            return sprite.getPosition().y > 650.0f;
        } else {
            return fallbackShape.getPosition().y > 650.0f;
        }
    }

    const sf::Sprite& getSprite() const {
        return sprite;
    }

    const sf::RectangleShape& getFallbackShape() const {
        return fallbackShape;
    }

    bool isUsingTexture() const {
        return useTexture;
    }

    sf::FloatRect getBounds() const {
        if (useTexture) {
            return sprite.getGlobalBounds();
        } else {
            return fallbackShape.getGlobalBounds();
        }
    }

    sf::Vector2f getPosition() const {
        if (useTexture) {
            return sprite.getPosition();
        } else {
            return fallbackShape.getPosition();
        }
    }
};
