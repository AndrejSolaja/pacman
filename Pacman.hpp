#pragma once
#include "Actor.hpp"
class Game;

class Pacman : public Actor<PacmanState>
{
public:
	Pacman(Grid* grid);

	float getSpeed() const override;
	void updateMovement(Game* game) override;
	int getScore() const { return score; }

private:
	int score;
};

