#include "Game.hpp"
#include <iostream>

Game::Game()
    :window(sf::VideoMode({ 1000, 907 }), "Pac-Man"),
    player(20.f),
    playerSpeed(2.5),
    direction(DirectionEnum::NONE)
{
    window.setFramerateLimit(60);
    player.setFillColor(sf::Color::Yellow);
    player.setPosition({500.f, 350.f});
    
    

    
    // 32x29
    map_layout = {
        "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX",
        "X                              X",
        "X                              X",
        "X                              X",
        "X     XXXXX                    X",
        "X     X   X         XXXX       X",
        "X     X   X            X       X",
        "X     XXXXX         XXXX       X",
        "X                              X",
        "X                              X",
        "X                              X",
        "X                              X",
        "X                              X",
        "X                              X",
        "X               XXXXXX         X",
        "X               X    X         X",
        "X               X    X         X",
        "X               XXXXXX         X",
        "X                              X",
        "X                     XXXX     X",
        "X                     X  X     X",
        "X                     X  X     X",
        "X                     XXXX     X",
        "X                              X",
        "X               X              X",
        "X                X             X",
        "X                 X            X",
        "X                  X           X",
        "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX",
    };

    gridHeight = map_layout.size();
    gridWidth = map_layout[0].size();

    player.setRadius(window.getSize().x / gridWidth);
}

void Game::run()
{
    while (window.isOpen())
    {
        handleEvents();
        
        update();
        render();
    }

}

void Game::handleEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();
        
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            std::cout << "keyPressed->scancode" << std::endl;
            if (keyPressed->scancode == sf::Keyboard::Scancode::A) {
                direction = DirectionEnum::LEFT;
            }
            if (keyPressed->scancode == sf::Keyboard::Scancode::D) {
                direction = DirectionEnum::RIGHT;
            }
            if (keyPressed->scancode == sf::Keyboard::Scancode::S) {
                direction = DirectionEnum::DOWN;
            }
            if (keyPressed->scancode == sf::Keyboard::Scancode::W) {
                direction = DirectionEnum::UP;
            }
        }
    }
}

void Game::render()
{
    window.clear();

    // Draw ..
    window.draw(player);
    mapRender();

    window.display();
}

void Game::mapRender()
{
    float tileWidth = window.getSize().x / gridWidth;
    float tileHeight = window.getSize().y / gridHeight;
    
    
    for (int i = 0; i < gridHeight; i++) {
        for (int j = 0; j < gridWidth; j++) {
            if (map_layout[i][j] == 'X') {
                sf::RectangleShape mapTile = sf::RectangleShape({ tileWidth, tileHeight });
                mapTile.setPosition({ j * tileWidth , i * tileHeight });
                window.draw(mapTile);
            }
        }
    }

}

void Game::update()
{
    // Movement 
    if (direction == DirectionEnum::LEFT) {
        player.move({-playerSpeed, 0});
    }
    if (direction == DirectionEnum::RIGHT) {
        player.move({ playerSpeed, 0 });
    }
    if (direction == DirectionEnum::DOWN) {
        player.move({ 0, playerSpeed });
    }
    if (direction == DirectionEnum::UP) {
        player.move({ 0, -playerSpeed });
    }
    

}
