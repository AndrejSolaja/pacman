#include "Ghost.hpp"
#include <iostream>

Ghost::Ghost(sf::IntRect intRect, sf::Vector2f position, float speed, DirectionEnum direction, Grid* grid, Tile* homeTile)
	: Actor(intRect, position, speed, direction, grid), homeTile(homeTile), targetTile(homeTile){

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
			potDir.second = grid->tileDistance(tile, targetTile);
			//std::cout << potDir.first << ": " << potDir.second << std::endl;
		}
		else {
			// Random big number
			potDir.second = 255;
		}
	}
	//std::cout << "====================" << std::endl;

	// Find shortest distance
	auto minIt = std::min_element(
		potentialDirections.begin(),
		potentialDirections.end(),
		[](const auto& a, const auto& b) {
			return a.second < b.second;
		}
	);

	// Set queuedDirection unless its already moving in desired direction
	if (minIt->first != direction) {
		queuedDirection = minIt->first;
	}

	//std::cout << "Queued: " << queuedDirection << std::endl;

}



