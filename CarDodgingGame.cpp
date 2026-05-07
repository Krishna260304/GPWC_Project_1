#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include "EnemyCar.hpp"
#include "PlayerCar.hpp"

using namespace sf;
using namespace std;

void centerText(Text &text, float centerX, float centerY)
{
    FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(centerX, centerY);
}

void alignTextRight(Text &text, float rightX, float y)
{
    FloatRect bounds = text.getLocalBounds();
    text.setPosition(rightX - bounds.left - bounds.width, y);
}

enum GameState
{
    MENU,
    PLAYING,
    PAUSED,
    GAMEOVER
};

enum Difficulty
{
    EASY,
    MEDIUM,
    HARD
};

int main()
{
    srand(static_cast<unsigned>(time(0)));

    RenderWindow window(VideoMode(800, 600), "Car Dodging Game");
    window.setFramerateLimit(60);

    GameState state = MENU;
    Difficulty diff = MEDIUM;

    Font font;
    font.loadFromFile("Font/KOMIKAP_.ttf");

    Text scoreText;
    Text speedText;
    Text menuTitleText;
    Text menuOptionsText;
    Text overlayTitleText;
    Text overlayPromptText;

    scoreText.setFont(font);
    speedText.setFont(font);
    menuTitleText.setFont(font);
    menuOptionsText.setFont(font);
    overlayTitleText.setFont(font);
    overlayPromptText.setFont(font);

    scoreText.setCharacterSize(20);
    speedText.setCharacterSize(20);
    menuTitleText.setCharacterSize(35);
    menuOptionsText.setCharacterSize(30);
    overlayTitleText.setCharacterSize(35);
    overlayPromptText.setCharacterSize(30);

    scoreText.setFillColor(Color::White);
    speedText.setFillColor(Color::White);
    menuTitleText.setFillColor(Color::White);
    menuOptionsText.setFillColor(Color::White);
    overlayTitleText.setFillColor(Color::White);
    overlayPromptText.setFillColor(Color::White);

    menuOptionsText.setLineSpacing(1.3f);
    overlayPromptText.setLineSpacing(1.2f);

    scoreText.setPosition(20.0f, 10.0f);

    PlayerCar player;
    vector<EnemyCar> enemies;

    float spawnTimer = 0.0f;
    float spawnInterval = 1.5f;
    float baseEnemySpeed = 200.0f;
    float roadSpeed = 320.0f;
    float roadOffset = 0.0f;
    const float lanes[] = {175.0f, 350.0f, 525.0f};
    int score = 0;
    int speedLevel = 1;
    float gameTime = 0.0f;

    string enemyTextures[] = {
        "Graphics/RedCar1.png",
        "Graphics/RedCar2.png",
        "Graphics/YellowCar1.png",
        "Graphics/YellowCar2.png",
        "Graphics/YellowCar3.png"};

    Clock clock;

    auto applyDifficultySettings = [&]()
    {
        switch (diff)
        {
        case EASY:
            speedLevel = 1;
            spawnInterval = 2.0f;
            baseEnemySpeed = 150.0f;
            roadSpeed = 180.0f;
            break;
        case MEDIUM:
            speedLevel = 2;
            spawnInterval = 1.5f;
            baseEnemySpeed = 250.0f;
            roadSpeed = 280.0f;
            break;
        case HARD:
            speedLevel = 3;
            spawnInterval = 1.0f;
            baseEnemySpeed = 350.0f;
            roadSpeed = 380.0f;
            break;
        }
    };

    auto startRound = [&]()
    {
        score = 0;
        gameTime = 0.0f;
        spawnTimer = 0.0f;
        enemies.clear();
        roadOffset = 0.0f;
        player.reset();
        applyDifficultySettings();
        state = PLAYING;
    };

    auto readDifficultyKey = [](Keyboard::Key key, Difficulty &selectedDifficulty)
    {
        if (key == Keyboard::Num1 || key == Keyboard::Numpad1)
        {
            selectedDifficulty = EASY;
            return true;
        }
        if (key == Keyboard::Num2 || key == Keyboard::Numpad2)
        {
            selectedDifficulty = MEDIUM;
            return true;
        }
        if (key == Keyboard::Num3 || key == Keyboard::Numpad3)
        {
            selectedDifficulty = HARD;
            return true;
        }
        return false;
    };

    while (window.isOpen())
    {
        Time dt = clock.restart();
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Escape)
                {
                    if (state == PLAYING)
                    {
                        state = PAUSED;
                    }
                    else if (state == PAUSED)
                    {
                        state = PLAYING;
                    }
                }

                Difficulty selectedDifficulty;
                if ((state == MENU || state == GAMEOVER) && readDifficultyKey(event.key.code, selectedDifficulty))
                {
                    diff = selectedDifficulty;
                    startRound();
                }

                if (state == GAMEOVER && event.key.code == Keyboard::Enter)
                {
                    startRound();
                }
            }
        }

        if (state == PLAYING)
        {
            gameTime += dt.asSeconds();
            roadOffset += roadSpeed * dt.asSeconds();
            if (roadOffset >= 80.0f)
            {
                roadOffset -= 80.0f;
            }
            if (gameTime > 10.0f)
            {
                baseEnemySpeed += 25.0f;
                spawnInterval = max(0.5f, spawnInterval - 0.1f);
                gameTime = 0.0f;
            }

            player.update(dt);
            spawnTimer += dt.asSeconds();

            if (spawnTimer >= spawnInterval)
            {
                spawnTimer = 0.0f;
                int laneIndex = rand() % 3;
                float startX = lanes[laneIndex];
                float speedVariation = static_cast<float>(rand() % 60 - 30);
                int texIndex = rand() % 5;

                enemies.emplace_back(startX, baseEnemySpeed + speedVariation, enemyTextures[texIndex]);
            }

            for (size_t i = 0; i < enemies.size(); i++)
            {
                enemies[i].update(dt);

                if (player.getBounds().intersects(enemies[i].getBounds()))
                {
                    state = GAMEOVER;
                }

                if (enemies[i].isOffScreen())
                {
                    enemies.erase(enemies.begin() + i);
                    score += 10;
                    i--;
                }
            }

            scoreText.setString("SCORE: " + to_string(score));
            speedText.setString("SPEED: " + to_string(speedLevel));
            alignTextRight(speedText, 780.0f, 10.0f);
        }

        window.clear(Color::Black);

        if (state == MENU)
        {
            menuTitleText.setString("CAR DODGING GAME");
            menuOptionsText.setString("PRESS 1: EASY\nPRESS 2: MEDIUM\nPRESS 3: HARD");

            centerText(menuTitleText, 400.0f, 230.0f);
            centerText(menuOptionsText, 400.0f, 380.0f);

            window.draw(menuTitleText);
            window.draw(menuOptionsText);
        }
        else
        {
            RectangleShape road(Vector2f(800.0f, 600.0f));
            road.setPosition(0.0f, 0.0f);
            road.setFillColor(Color::Black);
            window.draw(road);

            for (float y = -80.0f + roadOffset; y < 680.0f; y += 80.0f)
            {
                RectangleShape line1(Vector2f(10.0f, 40.0f));
                line1.setPosition(310.0f, y);
                line1.setFillColor(Color::White);
                window.draw(line1);

                RectangleShape line2(Vector2f(10.0f, 40.0f));
                line2.setPosition(480.0f, y);
                line2.setFillColor(Color::White);
                window.draw(line2);
            }

            window.draw(player.getSprite());
            for (auto &enemy : enemies)
            {
                if (enemy.isUsingTexture())
                {
                    window.draw(enemy.getSprite());
                }
                else
                {
                    window.draw(enemy.getFallbackShape());
                }
            }

            window.draw(scoreText);
            window.draw(speedText);

            if (state == PAUSED)
            {
                overlayTitleText.setString("PAUSED");
                overlayPromptText.setString("PRESS ESC TO RESUME");

                centerText(overlayTitleText, 400.0f, 260.0f);
                centerText(overlayPromptText, 400.0f, 330.0f);

                window.draw(overlayTitleText);
                window.draw(overlayPromptText);
            }
            else if (state == GAMEOVER)
            {
                overlayTitleText.setString("GAME OVER");
                overlayPromptText.setString("PRESS 1, 2 OR 3 TO PLAY AGAIN");

                centerText(overlayTitleText, 400.0f, 260.0f);
                centerText(overlayPromptText, 400.0f, 330.0f);

                window.draw(overlayTitleText);
                window.draw(overlayPromptText);
            }
        }

        window.display();
    }

    return 0;
}
