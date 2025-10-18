#pragma once
#include <iostream>
#include "Game.hpp"
#include "Enums.hpp"
#include "ResourceManager.hpp"
#include "Consts.hpp"

Game::Game()
    :window(sf::VideoMode({ RESOLUTION_X, RESOLUTION_Y }), "Pac-Man"),
    player(11),
    playerSpeed(1.25),
    direction(DirectionEnum::RIGHT),
    queuedDirection(DirectionEnum::NONE)

{
    window.setFramerateLimit(60);
    player.setFillColor(sf::Color::Yellow);
    // Cell row=26, col=13 is left part of starting 2 

    player.setOrigin({ player.getLocalBounds().size.x / 2.f, player.getLocalBounds().size.y / 2.f });
    player.setPosition({ 13.5 * 24, 26.5 * 24 });
    
   
    

    // 31x28 playable
    // 3 offset up
    // 2 offset down
    std::vector<std::string> gridLayout = {
        "XXXXXXXXXXXXXXXXXXXXXXXXXXXX",
        "X............XX............X",
        "X.XXXX.XXXXX.XX.XXXXX.XXXX.X",
        "X@XXXX.XXXXX.XX.XXXXX.XXXX@X",
        "X.XXXX.XXXXX.XX.XXXXX.XXXX.X",
        "X..........................X",
        "X.XXXX.XX.XXXXXXXX.XX.XXXX.X",
        "X.XXXX.XX.XXXXXXXX.XX.XXXX.X",
        "X......XX....XX....XX......X",
        "XXXXXX.XXXXX XX XXXXX.XXXXXX",
        "XXXXXX.XXXXX XX XXXXX.XXXXXX",
        "XXXXXX.XX          XX.XXXXXX",
        "XXXXXX.XX XXXOOXXX XX.XXXXXX",
        "XXXXXX.XX XOOOOOOX XX.XXXXXX",
        "      .   XOOOOOOX   .      ",
        "XXXXXX.XX XOOOOOOX XX.XXXXXX",
        "XXXXXX.XX XXXXXXXX XX.XXXXXX",
        "XXXXXX.XX          XX.XXXXXX",
        "XXXXXX.XX XXXXXXXX XX.XXXXXX",
        "XXXXXX.XX XXXXXXXX XX.XXXXXX",
        "X............XX............X",
        "X.XXXX.XXXXX.XX.XXXXX.XXXX.X",
        "X.XXXX.XXXXX.XX.XXXXX.XXXX.X",
        "X@..XX.......  .......XX..@X",
        "XXX.XX.XX.XXXXXXXX.XX.XX.XXX",
        "XXX.XX.XX.XXXXXXXX.XX.XX.XXX",
        "X......XX....XX....XX......X",
        "X.XXXXXXXXXX.XX.XXXXXXXXXX.X",
        "X.XXXXXXXXXX.XX.XXXXXXXXXX.X",
        "X..........................X",
        "XXXXXXXXXXXXXXXXXXXXXXXXXXXX",
    };

 
    //Init grid
    grid = Grid(gridLayout);
    // Find starting player tile
    updatePlayerTile();
    // Set him to starting position between 2 tiles
    //player.setPosition(playerTile->getCenterPosition());
    //player.move({ 13.f , 0 });
    

}

void Game::run()
{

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
        
        // KEYBOARD 
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            // GRID TOGGLE
            if (keyPressed->scancode == sf::Keyboard::Scancode::G) {
                showGrid = !showGrid;
                continue;
            }
            // MOVEMENT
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

    grid.render(window , showGrid);

    

    // Player 
    window.draw(player);
    
    
    // Foods 
    /*for (auto x : foodList) {
        window.draw(x);
    }*/

    //Score
    sf::Text score_text(ResourceManager::instance().getFont("resources/Emulogic-zrEw.ttf"));
    /*score_text.setString(std::to_string(score));*/
    score_text.setString("Score:" + std::to_string(score));
    score_text.setCharacterSize(24);
    score_text.setPosition({ 300.f, 30.f });
    
    window.draw(score_text);

   

    window.display();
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

    // Check if outside of map for teleport
    if (player.getPosition().x < - player.getLocalBounds().size.x) {
        player.setPosition(nextTile->getCenterPosition() + sf::Vector2f{ nextTile->getRectangle().getSize().x * 1.f, 0.f });
    }
    if (player.getPosition().x > RESOLUTION_X + player.getLocalBounds().size.x) {
        player.setPosition(nextTile->getCenterPosition() - sf::Vector2f{ nextTile->getRectangle().getSize().x * 1.f, 0.f });
    }

    // Check if eating food
    if (playerTile->hasFood() && isNearCenter()) {
        score += playerTile->eatFood();
    }


  


    

}
