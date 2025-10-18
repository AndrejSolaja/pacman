#pragma once
#include "Actor.hpp"

class Pacman : public Actor
{
public:
	Pacman()
		: Actor(sf::IntRect({ 473, 1 }, { 13, 13 }), { 13.5 * 24, 26.5 * 24 }, 1.25, DirectionEnum::RIGHT) {
	}


private:

};

