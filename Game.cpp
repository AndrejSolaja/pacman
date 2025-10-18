#pragma once
#include <iostream>
#include "Game.hpp"
#include "Enums.hpp"


#define RESOLUTION_X 672
#define RESOLUTION_Y 864

Game::Game()
    :window(sf::VideoMode({ RESOLUTION_X, RESOLUTION_Y }), "Pac-Man"),
    player(11),
    playerSpeed(1.25),
    direction(DirectionEnum::NONE),
    queuedDirection(DirectionEnum::NONE)

{
    window.setFramerateLimit(60);
    player.setFillColor(sf::Color::Yellow);
    player.setPosition({ 500.f, 350.f });
    player.setOrigin({ player.getLocalBounds().size.x / 2.f, player.getLocalBounds().size.y / 2.f });
    
    if (!font.openFromFile("resources/Emulogic-zrEw.ttf")) {
        std::cout << "Failed to load font" << std::endl;
    }
    
    // 31x28 playable
    // 3 offset up
    // 2 offset down
    std::vector<std::string> gridLayout = {
    "XXXXXXXXXXXXXXXXXXXXXXXXXXXX",
    "X  XXXXXXXXXXX             X",
    "X  X         X             X",
    "X  X         X             X",
    "X  X  XXXXX  X             X",
    "X  X  X   X  X    XXXX     X",
    "X  X  X   X  X       X     X",
    "X     XXXXX       XXXX     X",
    "X                          X",
    "XXXXXXXX                   X",
    "X      XXX                 X",
    "X XXXX                     X",
    "X XXXX XXX                 X",
    "X XXXX X                   X",
    "X      X      XXXXXX       X",
    "X XXXX X      X    X       X",
    "X             X    X       X",
    "X             XXXXXX       X",
    "X                          X",
    "X                   XXXX   X",
    "X                   X  X   X",
    "X                   X  X   X",
    "X                   XXXX   X",
    "                            ",
    "                            ",
    "X  X  X  X  X  X  X  X  X  X",
    "X  X  X  X  X  X  X  X  X  X",
    "X  X  X  X  X  X  X  X  X  X",
    "X                          X",
    "X                          X",
    "XXXXXXXXXXXXXXXXXXXXXXXXXXXX",
    };

 
    grid = Grid(gridLayout);
    // Find starting player tile
    updatePlayerTile();
    player.setPosition(playerTile->getCenterPosition());
    

}

void Game::run()
{
    defineFood();

    while (window.isOpen())
    {
        handleEvents();
        
        update();
        render();

        //std::cout << "Direction: " << direction << " Queued: " << queuedDirection << std::endl;

    }

}

void Game::handleEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();
        
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            DirectionEnum newDirection = DirectionEnum::NONE;
            if (keyPressed->scancode == sf::Keyboard::Scancode::A) {
                newDirection = DirectionEnum::LEFT;
            }
            if (keyPressed->scancode == sf::Keyboard::Scancode::D) {
                newDirection = DirectionEnum::RIGHT;
            }
            if (keyPressed->scancode == sf::Keyboard::Scancode::S) {
                newDirection = DirectionEnum::DOWN;
            }
            if (keyPressed->scancode == sf::Keyboard::Scancode::W) {
                newDirection = DirectionEnum::UP;
            }

            if (newDirection == direction) {
                queuedDirection = DirectionEnum::NONE;
            }
            else {
                queuedDirection = newDirection;
            }
            
        }
    }
}

void Game::render()
{
    window.clear();

    // Grid
    grid.render(window);

    // Player 
    window.draw(player);
    
    
    // Foods 
    for (auto x : foodList) {
        window.draw(x);
    }

    //Score
    sf::Text score_text(font);
    /*score_text.setString(std::to_string(score));*/
    score_text.setString("Score:" + std::to_string(score));
    score_text.setCharacterSize(24);
    score_text.setPosition({ 300.f, 30.f });
    
    window.draw(score_text);

    window.display();
}


void Game::defineFood()
{
    sf::CircleShape food = sf::CircleShape(5.f);
    food.setPosition({ 100.f,150.f });
    food.setFillColor(sf::Color::Magenta);
    window.draw(food);
    foodList.push_back(food);
}

void Game::updatePlayerTile()
{
    for (int i = 0; i < grid.getRowCnt(); i++) {
        for (int j = 0; j < grid.getColCnt(); j++) {
            if (grid.isShapeInTile(player, grid.getGrid()[i][j])) {
                if (playerTile != nullptr) {
                    Tile* previousTile = playerTile;
                    previousTile->getRectangle().setFillColor(sf::Color::Transparent);
                }
                playerTile = &grid.getGrid()[i][j];
                playerTile->getRectangle().setFillColor(sf::Color::Red);
            }
            
        }
    }
}

void Game::takeTurn(DirectionEnum newDirection)
{
    // allign player to center
    sf::Vector2f center = playerTile->getCenterPosition();

    if (!isReverse(direction, newDirection))
        player.setPosition(center);

    direction = newDirection;

}

bool Game::isNearCenter()
{
    // Check if player center is near playerTile center
    sf::Vector2f playerPosition = player.getPosition();
    sf::Vector2f tileCenterPosition = playerTile->getCenterPosition();
    
    float diff = std::max(std::abs(playerPosition.x - tileCenterPosition.x),
                            std::abs(playerPosition.y - tileCenterPosition.y));

    return diff < 2.0;

}


void Game::update()
{
    updatePlayerTile();

    sf::Vector2f lastPosition = player.getPosition();


    //Turns
    if (queuedDirection != DirectionEnum::NONE) {
        Tile* nextTile = grid.nextTile(playerTile, queuedDirection);
        if (nextTile->isLegal() && (isNearCenter() || isReverse(direction , queuedDirection))) {
            takeTurn(queuedDirection);
            queuedDirection = DirectionEnum::NONE;
        }
    }

    // Real Movement 
    if (direction == DirectionEnum::LEFT) {
        player.move({ -playerSpeed, 0 });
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




    //Collision with wall
    Tile* nextTile = grid.nextTile(playerTile, direction);
    if (!nextTile->isLegal() && isNearCenter()) {
        player.setPosition(playerTile->getCenterPosition());
        direction = DirectionEnum::NONE;
    }

    // Check if outside of map
    if (player.getPosition().x < 0) {
        player.setPosition(nextTile->getCenterPosition() + sf::Vector2f{ nextTile->getRectangle().getSize().x / 2.f, 0.f });
    }
    if (player.getPosition().x > RESOLUTION_X) {
        player.setPosition(nextTile->getCenterPosition() - sf::Vector2f{ nextTile->getRectangle().getSize().x / 2.f, 0.f });
    }


    // Collision with food
    for (auto food = foodList.begin(); food != foodList.end(); food++) {
        if (auto inter = player.getGlobalBounds().findIntersection((*food).getGlobalBounds())) {
            foodList.erase(food);
            score++;
            break;
        }
    }


    

}
