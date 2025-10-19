#pragma once
#include <SFML/Graphics.hpp>
#include "Grid.hpp"
#include "Pacman.hpp"

class Game
{
public:
	Game();
	void run();

private:

	sf::RenderWindow window;

	sf::Font font;
	int score;

	Grid grid;
	Tile* playerTile;
	bool showGrid;

	Pacman pacman;

	void handleEvents();
	void render();
	void update(float delta);

	bool isNearCenter();
};

