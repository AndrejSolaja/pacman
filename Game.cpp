#pragma once
#include <iostream>
#include "Game.hpp"
#include "Enums.hpp"
#include "ResourceManager.hpp"
#include "Consts.hpp"

Game::Game()
    :window(sf::VideoMode({ RESOLUTION_X, RESOLUTION_Y }), "Pac-Man"), 
    grid(std::vector<std::string>{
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
        }),
    pacman(&grid),
    blinky(&grid)
{

    window.setFramerateLimit(60);
    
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
    blinky.render(window);

    //Score
    sf::Text score_text(ResourceManager::instance().getFont("resources/Emulogic-zrEw.ttf"));
    score_text.setString("Score:" + std::to_string(pacman.getScore()));
    score_text.setCharacterSize(24);
    score_text.setPosition({ 300.f, 30.f });
    window.draw(score_text);

    window.display();
}

void Game::update(float delta)
{
    pacman.updateActorTile(grid);
    pacman.updateAnimation(delta);
    pacman.updateMovement();

    blinky.updateActorTile(grid);
    blinky.updateAnimation(delta);
    blinky.updateTarget(pacman);
    blinky.updateNextDirection();
    blinky.updateMovement();

}
