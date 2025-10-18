#pragma once
#include <SFML/Graphics.hpp>
#include "Grid.hpp"
#include "Actor.hpp"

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

	// Player TODO : DELETE
	sf::CircleShape player;
	float playerSpeed;
	DirectionEnum direction;
	DirectionEnum queuedDirection;
	// ====================

	void handleEvents();
	void render();
	void update();

	void updatePlayerTile();
	void takeTurn(DirectionEnum newDirection);
	bool isNearCenter();
};

