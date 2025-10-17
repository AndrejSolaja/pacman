#pragma once
#include <SFML/Graphics.hpp>

class Game
{
public:
	Game();
	void run();

private:
	enum DirectionEnum {
		NONE,
		LEFT,
		RIGHT,
		UP,
		DOWN
	};

	sf::RenderWindow window;
	sf::CircleShape player;
	float playerSpeed;
	DirectionEnum direction;

	float gridWidth;
	float gridHeight;
	std::vector<std::string> map_layout;

	void handleEvents();
	void render();
	void mapRender();
	void update();
};

