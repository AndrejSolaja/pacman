#include "Ghost.hpp"
#include <iostream>

Ghost::Ghost(sf::IntRect intRect, sf::Vector2f position, float speed, DirectionEnum direction, Grid* grid, Tile* homeTile, Tile* scatterTile)
	: Actor(intRect, position, speed, direction, grid), homeTile(homeTile), targetTile(homeTile), scatterTile(scatterTile){

	// Initial state is always SCATTER
	state = GhostState::SCATTER;

	//FRIGHTENED
		Animation animationFrightened = Animation(&getSprite());
		animationFrightened.addFrame({ sf::IntRect({585, 65}, {14, 14}), 0.2 });
		animationFrightened.addFrame({ sf::IntRect({601, 65}, {14, 14}), 0.2 });

		animationController.addStateAnimation(GhostState::FRIGHTENED, DirectionEnum::NONE, animationFrightened);
		animationController.addStateAnimation(GhostState::FRIGHTENED, DirectionEnum::RIGHT, animationFrightened);
		animationController.addStateAnimation(GhostState::FRIGHTENED, DirectionEnum::LEFT, animationFrightened);
		animationController.addStateAnimation(GhostState::FRIGHTENED, DirectionEnum::UP, animationFrightened);
		animationController.addStateAnimation(GhostState::FRIGHTENED, DirectionEnum::DOWN, animationFrightened);

	//DEAD
		//NONE ( Wont be used, but needs all directions defined )
		Animation noneAnimation = Animation(&getSprite());
		noneAnimation.addFrame({ sf::IntRect({585, 81}, {14, 14}), 0.1 });
		animationController.addStateAnimation(GhostState::DEAD, DirectionEnum::NONE, noneAnimation);

		//RIGHT
		Animation rightAnimation = Animation(&getSprite());
		rightAnimation.addFrame({ sf::IntRect({585, 81}, {14, 14}), 0.1 });
		rightAnimation.addFrame({ sf::IntRect({585, 81}, {14, 14}), 0.1 });
		animationController.addStateAnimation(GhostState::DEAD, DirectionEnum::RIGHT, rightAnimation);

		//LEFT
		Animation leftAnimation = Animation(&getSprite());
		leftAnimation.addFrame({ sf::IntRect({601, 81}, {14, 14}), 0.1 });
		leftAnimation.addFrame({ sf::IntRect({601, 81}, {14, 14}), 0.1 });
		animationController.addStateAnimation(GhostState::DEAD, DirectionEnum::LEFT, leftAnimation);

		//UP
		Animation upAnimation = Animation(&getSprite());
		upAnimation.addFrame({ sf::IntRect({617, 81}, {14, 14}), 0.1 });
		upAnimation.addFrame({ sf::IntRect({617, 81}, {14, 14}), 0.1 });
		animationController.addStateAnimation(GhostState::DEAD, DirectionEnum::UP, upAnimation);

		//DOWN
		Animation downAnimation = Animation(&getSprite());
		downAnimation.addFrame({ sf::IntRect({633, 81}, {14, 14}), 0.1 });
		downAnimation.addFrame({ sf::IntRect({633, 81}, {14, 14}), 0.1 });
		animationController.addStateAnimation(GhostState::DEAD, DirectionEnum::DOWN, downAnimation);
}

void Ghost::updateNextDirection()
{
	// So it doesnt override itself upon entering tile before doing the turn
	if (queuedDirection != DirectionEnum::NONE) {
		return;
	}

	Tile* nextTile = grid->nextTile(currentTile, direction);

	std::vector<DirectionEnum> allDirections = { DirectionEnum::UP, DirectionEnum::DOWN, DirectionEnum::LEFT, DirectionEnum::RIGHT };
	std::vector<std::pair<DirectionEnum, float>> potentialDirections;
	std::vector<std::pair<DirectionEnum, float>> legalDirections;

	// Get potential directions
	for (auto x : allDirections) {
		if (x != getReverse(direction)) {
			potentialDirections.push_back({x, 0});
		}
	}

	
	// Calculate distances
	for (auto& potDir : potentialDirections) {
		Tile* tile = grid->nextTile(nextTile, potDir.first);
		if (tile->isLegal()) {
			potDir.second = grid->tileDistance(tile, targetTile, currentTile);
			legalDirections.push_back(potDir);
		}
	}

	// Stop if there are no legal paths
	if (legalDirections.size() == 0) {
		return;
	}

	// If in frightened state, choose random
	if(state == GhostState::FRIGHTENED) {
		int randomNumber = std::rand() % legalDirections.size();
		queuedDirection = legalDirections[randomNumber].first;
		return;
	}

	// Find shortest distance
	auto minIt = std::min_element(
		legalDirections.begin(),
		legalDirections.end(),
		[](const auto& a, const auto& b) {
			return a.second < b.second;
		}
	);

	// Set queuedDirection unless its already moving in desired direction
	if (minIt->first != direction) {
		queuedDirection = minIt->first;
	}


}

void Ghost::updateMovement(Game* game)
{
	Actor::updateMovement(game);

	// Check if reached home base while dead
	if (currentTile == homeTile && state == GhostState::DEAD) {
		// Revive
		state = GhostState::CHASE;
	}


}


float Ghost::getSpeed() const
{
	switch (state) {
	case GhostState::DEAD:
		return GHOST_DEAD_SPEED;
	case GhostState::FRIGHTENED:
		return GHOST_FRIGHT_SPEED;
	default:
		return GHOST_START_SPEED;
	}
}
