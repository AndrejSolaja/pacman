#pragma once
#include <SFML/Graphics.hpp>
#include "Grid.hpp"
#include "Pacman.hpp"
#include "Blinky.hpp"

class Game
{
public:
	Game();
	void run();

private:

	sf::RenderWindow window;

	sf::Font font;

	Grid grid;
	Tile* playerTile;
	bool showGrid;

	Pacman pacman;
	Blinky blinky;

	void handleEvents();
	void render();
	void update(float delta);

	bool isNearCenter();
};

