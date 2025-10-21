#pragma once
#include <SFML/Graphics.hpp>
#include "Grid.hpp"
#include "Pacman.hpp"
#include <stack>
#include "Ghost.hpp"

class Game
{
public:
	Game();
	void run();

	sf::RenderWindow window;

	sf::Font font;

	Grid grid;
	Tile* playerTile;
	bool showGrid;
	int foodLeft = 244;

	Pacman pacman;
	std::vector<Ghost*> ghosts;

	void handleEvents();
	void render();
	void update(float delta);

	void triggerFright();
	void cycleGlobalGhostState(float delta);

	void pause() { running = false; }
	void resume() { running = true; }
	void togglePause() { running = !running; }
	void triggerEnd() { 
		pacman.setState(PacmanState::DEAD);
		endingSequence = true; 
	}

private:
	bool running = true;
	bool endingSequence = false;
	std::stack<float> timeForStateSwitch;
	GhostState globalGhostState = GhostState::SCATTER;
	GhostState globalGhostStateBeforeFright = GhostState::SCATTER;
	float frightTimeRemaining = FRIGHT_TIME;
};

