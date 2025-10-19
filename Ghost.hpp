#pragma once
#include "Actor.hpp"
#include "Enums.hpp"
class Ghost : public Actor
{
public:

	Ghost(sf::IntRect intRect, sf::Vector2f position, float speed, DirectionEnum direction);

	virtual void updateTarget() = 0;
	virtual void updateNextDirection() = 0;

	void changeState(GhostState state) { state = state; }

private:
	GhostState state;
	Tile* homeTile;
	Tile* targetTile;
};

