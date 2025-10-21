#pragma once
#include "Actor.hpp"
#include "Enums.hpp"

class Pacman;

class Ghost : public Actor<GhostState>
{
public:

	Ghost(sf::IntRect intRect, sf::Vector2f position, float speed, DirectionEnum direction, Grid* grid, Tile* homeTile, Tile* scatterTile);

	float getSpeed() const override;
	virtual void updateTarget(Pacman& pacman, std::vector<Ghost*> ghosts) = 0;
	void updateNextDirection();
	void updateMovement(Game* game) override;

	void changeState(GhostState state) { state = state; }

protected:
	Tile* homeTile;
	Tile* targetTile;
	Tile* scatterTile;
};

