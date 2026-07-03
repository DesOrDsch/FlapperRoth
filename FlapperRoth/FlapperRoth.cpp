#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <string>
#include "SpriteObject.h"
#include <iostream>
#include <chrono>
#include <algorithm>
#include <random>
#include <fstream>

int main()
{
    


    // Other Variables
    int currentScore = 0;
    sf::Font minecraftFont;
    minecraftFont.openFromFile("Fonts/Minecraft.ttf");
    bool spacebarDebounce = false;
    std::string gamePhase = "Menu";
    int numberOfPipes = 0;
    SpriteObject* pipeList[8] = { nullptr };
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(-75, 75);
    int pipeOffset;
    int highScore = 0;

    // Read highscore file
    std::fstream highscoreFile;
    highscoreFile.open("Highscore.txt");
    highscoreFile >> highScore;
    highscoreFile.close();

    // Create the main window
    sf::RenderWindow window(sf::VideoMode({ 900, 600 }), "SFML window", sf::Style::None);
    SpriteObject flapperRoth(sf::Vector2f(150, 300), sf::Vector2f(0, 0), sf::Angle(sf::degrees(0)), 0, "Images/SephirothBirdy.png");
    flapperRoth.getSprite().setOrigin(sf::Vector2f(230.f, 200.f));
    flapperRoth.scaleObject(sf::Vector2f(0.25, 0.25));
    window.setFramerateLimit(60);
    window.setTitle("FlappyRoth");
    sf::Texture backgroundTexture;
    backgroundTexture.loadFromFile("Images/midgar.png");
    sf::Sprite backgroundSprite(backgroundTexture);

    // Setup Clock
    using clock = std::chrono::steady_clock;
    std::chrono::time_point now = clock::now();
    std::chrono::time_point lastTime = clock::now();
    clock::duration deltaTime{ 0 };
    clock::duration pipeTimer{ 0 };

    // Text
    sf::Text currentScoreText(minecraftFont, std::to_string(currentScore), 30);
    currentScoreText.setPosition(sf::Vector2f(850, 25));
    sf::Text menuText(minecraftFont, "Press Space to begin. Press escape to close.", 30);
    sf::Text highScoreText(minecraftFont, "Highscore: " + std::to_string(highScore), 30);
    highScoreText.setPosition(sf::Vector2f(25, 25));
    menuText.setPosition(sf::Vector2f(150, 450));

    // Music
    sf::Music music;
    music.openFromFile("Sounds/Monster Mash Dance Potion (Alternate Version) - ROBLOX.mp3");
    music.setVolume(20);
    music.setLoopPoints({ sf::seconds(0), sf::seconds(27.25) });
    music.setLooping(true);
    music.play();

    // Sounds
    sf::SoundBuffer wingFlapBuffer;
    wingFlapBuffer.loadFromFile("Sounds/birdFlap.mp3");
    sf::Sound wingFlap(wingFlapBuffer);
    wingFlap.setPlayingOffset(sf::milliseconds(200));
    sf::SoundBuffer loseClickBuffer;
    loseClickBuffer.loadFromFile("Sounds/click.wav");
    sf::Sound loseClick(loseClickBuffer);
    loseClick.setVolume(50);
    

    // Start the game loop
    while (window.isOpen())
    {
        // Process events
        while (const std::optional event = window.pollEvent())
        {
            // Close window: exit
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        now = clock::now();
        // calculate delta time
        if (gamePhase == "Game") {
            deltaTime = now - lastTime;
        }
        else if (gamePhase == "Menu") {
            deltaTime = std::chrono::milliseconds(0);
        }

        lastTime = now;
        // pipe timer
        pipeTimer = pipeTimer + deltaTime;
        if (pipeTimer >= std::chrono::milliseconds(2000)) {
            pipeTimer = std::chrono::milliseconds(0);
            pipeOffset = distrib(gen);
            SpriteObject* newPipe = new SpriteObject(sf::Vector2f(1000, -225 + pipeOffset), sf::Vector2f(-3, 0), sf::Angle(sf::degrees(0)), 0, "Images/FlappyRothPipes.png");
            newPipe->scaleObject(sf::Vector2f(0.3, 0.3));
            pipeList[numberOfPipes] = newPipe;
            numberOfPipes++;
            currentScore++;
            currentScoreText.setString(std::to_string(currentScore));
        }
     
        // Input Handling
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) and spacebarDebounce == false) {
            spacebarDebounce = true;

            // Start Game
            if (gamePhase == "Menu") {
                flapperRoth.setPosition(sf::Vector2f(150, 300));
                 for (int spriteNumber = 0; spriteNumber < 8; spriteNumber++) {
                    if (pipeList[spriteNumber] != nullptr) {
                        delete pipeList[spriteNumber];
                        pipeList[spriteNumber] = nullptr;
                        numberOfPipes = 0;
                        currentScore = 0;
                        currentScoreText.setString(std::to_string(currentScore));
                        highScoreText.setString("Highscore: " + std::to_string(highScore));
                        flapperRoth.setRotation(sf::Angle(sf::degrees(0)));
                    }
                }
            }

            gamePhase = "Game";
            flapperRoth.setRotationalVelocity(-5);
            flapperRoth.setVelocity(sf::Vector2f(0, -6.5));
            wingFlap.play();
        }
        if (flapperRoth.getRotation() < sf::degrees(-30)) {
            flapperRoth.setRotation(sf::Angle(sf::degrees(-30)));
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) == false) {
            spacebarDebounce = false;
        }
        if (flapperRoth.getVelocity().y < 5.6 and gamePhase == "Game") {
            flapperRoth.setVelocity(sf::Vector2f(0, flapperRoth.getVelocity().y + 0.3));
        }
        if (flapperRoth.getRotation() < sf::degrees(30) and gamePhase == "Game") {
             flapperRoth.setRotationalVelocity(flapperRoth.getRotationalVelocity() + 0.2);
        }
        else if (flapperRoth.getRotation() > sf::degrees(30) and gamePhase == "Game" and flapperRoth.getRotationalVelocity() > 0) {
            flapperRoth.setRotationalVelocity(0);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
            window.close();
        }

        // Object updates
        flapperRoth.updateObject();
        for (int spriteNumber = 0; spriteNumber < 8; spriteNumber++) {
            if (pipeList[spriteNumber] != nullptr) {
                pipeList[spriteNumber]->updateObject();
            }
        }

        // Check if player is out of bounds
        if (flapperRoth.getPositon().y > 600 or flapperRoth.getPositon().y < 0) {
            if (gamePhase == "Game") {
                loseClick.play();
            }
            gamePhase = "Menu";
            flapperRoth.setVelocity(sf::Vector2f(0, 0));
            flapperRoth.setRotationalVelocity(0);
            if (currentScore > highScore) {
                highscoreFile.open("Highscore.txt");
                highscoreFile << currentScore;
                highscoreFile.close();
                highScore = currentScore;
            }
            for (int spriteNumber = 0; spriteNumber < 8; spriteNumber++) {
                if (pipeList[spriteNumber] != nullptr) {
                    pipeList[spriteNumber]->setVelocity(sf::Vector2f(0, 0));
                }
            }

        }

        // Check for collision
        for (int spriteNumber = 0; spriteNumber < 8; spriteNumber++) {
            if (pipeList[spriteNumber] != nullptr) {
                if ((pipeList[spriteNumber]->getPositon().x - flapperRoth.getPositon().x < 25 and pipeList[spriteNumber]->getPositon().x - flapperRoth.getPositon().x > -75) and (flapperRoth.getPositon().y - pipeList[spriteNumber]->getPositon().y < 467 or flapperRoth.getPositon().y - pipeList[spriteNumber]->getPositon().y > 570)  ) {
                    if (gamePhase == "Game") {
                        loseClick.play();
                    }
                    gamePhase = "Menu";
                    flapperRoth.setRotationalVelocity(0);
                    flapperRoth.setVelocity(sf::Vector2f(0, 0));
                    if (currentScore > highScore) {
                        highscoreFile.open("Highscore.txt");
                        highscoreFile << currentScore;
                        highscoreFile.close();
                        highScore = currentScore;
                    }
                    for (int spriteNumber = 0; spriteNumber < 8; spriteNumber++) {
                        if (pipeList[spriteNumber] != nullptr) {
                            pipeList[spriteNumber]->setVelocity(sf::Vector2f(0, 0));
                        }
                    }
                }
            }
        }
        

        // Delete old pipes
        if (pipeList[0] != nullptr) {
            if (pipeList[0]->getPositon().x <= -100) {
                 delete pipeList[0];
                 pipeList[0] = nullptr;
                std::rotate(pipeList, pipeList + 1, pipeList + sizeof(pipeList) / sizeof(pipeList[0]));
                numberOfPipes = numberOfPipes - 1;
            }
        }

        // Clear screen
        window.clear();

        //draw background
        window.draw(backgroundSprite);

        // draw sprites
        window.draw(flapperRoth.getSprite());
        for (int spriteNumber = 0; spriteNumber < 8; spriteNumber++) {
            if (pipeList[spriteNumber] != nullptr) {
                window.draw(pipeList[spriteNumber]->getSprite());
            }
        }

        // draw text
        window.draw(currentScoreText);
        window.draw(highScoreText);
        if (gamePhase == "Menu") {
            window.draw(menuText);
        }

        // Update the window
        window.display();
    }
}