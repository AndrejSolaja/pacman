#pragma once
#include "Actor.hpp"



class Pacman : public Actor
{
public:
	Pacman(Grid* grid);

	void updateMovement() override;
	int getScore() const { return score; }

private:
	int score;
};

