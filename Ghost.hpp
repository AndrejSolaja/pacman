#pragma once
#include "Actor.hpp"
#include "Enums.hpp"
class Ghost : public Actor
{
public:

	Ghost(sf::IntRect intRect, sf::Vector2f position, float speed, DirectionEnum direction, Grid* grid, Tile* homeTile);

	virtual void updateTarget(Actor& pacman) = 0;
	void updateNextDirection();

	void changeState(GhostState state) { state = state; }

protected:
	GhostState state;
	Tile* homeTile;
	Tile* targetTile;
};

