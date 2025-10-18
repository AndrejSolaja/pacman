#pragma once
#include <SFML/Graphics.hpp>
#include "Grid.hpp"

class Game
{
public:
	Game();
	void run();

private:


	sf::RenderWindow window;
	sf::CircleShape player;
	float playerSpeed;
	DirectionEnum direction;
	DirectionEnum queuedDirection;

	sf::Font font; 
	int score;

	Grid grid;

	Tile* playerTile;

	std::list<sf::CircleShape> foodList;

	void handleEvents();
	void render();
	void update();

	void defineFood();

	void updatePlayerTile();

	void takeTurn(DirectionEnum newDirection);
	bool isNearCenter();
};

