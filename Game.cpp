#pragma once
#include <iostream>
#include "Game.hpp"
#include "Enums.hpp"
#include "ResourceManager.hpp"
#include "Consts.hpp"

Game::Game()
    :window(sf::VideoMode({ RESOLUTION_X, RESOLUTION_Y }), "Pac-Man")
{
    window.setFramerateLimit(60);
    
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

    
}

void Game::run()
{
    sf::Clock clock;
    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        handleEvents();
        update(dt);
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
            
            // Ignore multiple clicks in same direction
            if (newDirection == pacman.getDirection()) {
                pacman.setQueuedDirection(DirectionEnum::NONE);
            }
            else {
                pacman.setQueuedDirection(newDirection);
            }
            
        }
    }
}

void Game::render()
{
    window.clear();

    // Grid
    grid.render(window , showGrid);

    // Pacman 
    pacman.render(window);

    //Score
    sf::Text score_text(ResourceManager::instance().getFont("resources/Emulogic-zrEw.ttf"));
    score_text.setString("Score:" + std::to_string(score));
    score_text.setCharacterSize(24);
    score_text.setPosition({ 300.f, 30.f });
    window.draw(score_text);

    window.display();
}


bool Game::isNearCenter()
{
    // Check if player center is near playerTile center
    sf::Vector2f pacmanPosition = pacman.getSprite().getPosition();

    //sf::Vector2f playerPosition = player.getPosition();
    sf::Vector2f tileCenterPosition = pacman.getCurrentTile()->getCenterPosition();
    
    float diff = std::max(std::abs(pacmanPosition.x - tileCenterPosition.x),
                            std::abs(pacmanPosition.y - tileCenterPosition.y));

    return diff < PACMAN_START_SPEED ;

}

void Game::update(float delta)
{
    pacman.updateActorTile(grid);
    pacman.updateAnimation(delta);

    //Turns
    if (pacman.getQueuedDirection() != DirectionEnum::NONE) {
        Tile* nextTile = grid.nextTile(pacman.getCurrentTile(), pacman.getQueuedDirection());
        if (nextTile->isLegal() && (isNearCenter() || isReverse(pacman.getDirection(), pacman.getQueuedDirection()))) {
            pacman.takeTurn(pacman.getQueuedDirection());
            pacman.setQueuedDirection(DirectionEnum::NONE);
  
        }
    }

    // Real Movement 
    if (pacman.getDirection() == DirectionEnum::LEFT) {
        pacman.getSprite().move({-pacman.getSpeed(), 0});
    }
    if (pacman.getDirection() == DirectionEnum::RIGHT) {
        pacman.getSprite().move({ pacman.getSpeed(), 0 });
    }
    if (pacman.getDirection() == DirectionEnum::DOWN) {
        pacman.getSprite().move({ 0, pacman.getSpeed() });
    }
    if (pacman.getDirection() == DirectionEnum::UP) {
        pacman.getSprite().move({ 0, -pacman.getSpeed() });
    }


    //Collision with wall
    Tile* nextTile = grid.nextTile(pacman.getCurrentTile(), pacman.getDirection());
    if (!nextTile->isLegal() && isNearCenter()) {
        pacman.getSprite().setPosition(pacman.getCurrentTile()->getCenterPosition());
        pacman.setDirection(DirectionEnum::NONE);;
    }

    // Check if outside of map for teleport
    if (pacman.getSprite().getPosition().x < -pacman.getSprite().getLocalBounds().size.x) {
        pacman.getSprite().setPosition(nextTile->getCenterPosition() + sf::Vector2f{ nextTile->getRectangle().getSize().x * 1.f, 0.f });
    }
    if (pacman.getSprite().getPosition().x > RESOLUTION_X + pacman.getSprite().getLocalBounds().size.x) {
        pacman.getSprite().setPosition(nextTile->getCenterPosition() - sf::Vector2f{ nextTile->getRectangle().getSize().x * 1.f, 0.f });
    }

    // Check if eating food
    if (pacman.getCurrentTile()->hasFood() && isNearCenter()) {
        score += pacman.getCurrentTile()->eatFood();
    }


  


    

}
