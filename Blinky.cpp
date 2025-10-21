#include "Blinky.hpp"
#include "Pacman.hpp"
#include <iostream>

Blinky::Blinky(Grid* grid) 
	: Ghost(sf::IntRect({ 457, 65 }, { 14, 14 }), { 14.5 * 24, 14.5 * 24 }, GHOST_START_SPEED, DirectionEnum::NONE, grid, &grid->getGrid()[14][14], &grid->getGrid()[1][26])
{
	// BASE ANIMATION
	//NONE ( Wont be used, but needs all directions defined )
	Animation noneAnimation = Animation(&getSprite());
	noneAnimation.addFrame({ sf::IntRect({457, 65}, {14, 14}), 0.1 });
	noneAnimation.addFrame({ sf::IntRect({473, 65}, {14, 14}), 0.1 });
	animationController.addStateAnimation(GhostState::BASE, DirectionEnum::NONE, noneAnimation);
	animationController.addStateAnimation(GhostState::CHASE, DirectionEnum::NONE, noneAnimation);
	animationController.addStateAnimation(GhostState::SCATTER, DirectionEnum::NONE, noneAnimation);

	//RIGHT
	Animation rightAnimation = Animation(&getSprite());
	rightAnimation.addFrame({ sf::IntRect({457, 65}, {14, 14}), 0.1 });
	rightAnimation.addFrame({ sf::IntRect({473, 65}, {14, 14}), 0.1 });
	animationController.addStateAnimation(GhostState::BASE, DirectionEnum::RIGHT, rightAnimation);
	animationController.addStateAnimation(GhostState::CHASE, DirectionEnum::RIGHT, rightAnimation);
	animationController.addStateAnimation(GhostState::SCATTER, DirectionEnum::RIGHT, rightAnimation);

	//LEFT
	Animation leftAnimation = Animation(&getSprite());
	leftAnimation.addFrame({ sf::IntRect({489, 65}, {14, 14}), 0.1 });
	leftAnimation.addFrame({ sf::IntRect({505, 65}, {14, 14}), 0.1 });
	animationController.addStateAnimation(GhostState::BASE, DirectionEnum::LEFT, leftAnimation);
	animationController.addStateAnimation(GhostState::CHASE, DirectionEnum::LEFT, leftAnimation);
	animationController.addStateAnimation(GhostState::SCATTER, DirectionEnum::LEFT, leftAnimation);

	//UP
	Animation upAnimation = Animation(&getSprite());
	upAnimation.addFrame({ sf::IntRect({521, 65}, {14, 14}), 0.1 });
	upAnimation.addFrame({ sf::IntRect({537, 65}, {14, 14}), 0.1 });
	animationController.addStateAnimation(GhostState::BASE, DirectionEnum::UP, upAnimation);
	animationController.addStateAnimation(GhostState::CHASE, DirectionEnum::UP, upAnimation);
	animationController.addStateAnimation(GhostState::SCATTER, DirectionEnum::UP, upAnimation);

	//DOWN
	Animation downAnimation = Animation(&getSprite());
	downAnimation.addFrame({ sf::IntRect({553, 65}, {14, 14}), 0.1 });
	downAnimation.addFrame({ sf::IntRect({569, 65}, {14, 14}), 0.1 });
	animationController.addStateAnimation(GhostState::BASE, DirectionEnum::DOWN, downAnimation);
	animationController.addStateAnimation(GhostState::CHASE, DirectionEnum::DOWN, downAnimation);
	animationController.addStateAnimation(GhostState::SCATTER, DirectionEnum::DOWN, downAnimation);
}


void Blinky::updateTarget(Pacman& pacman, std::vector<Ghost*> ghosts)
{
	Tile* newTile = targetTile, * oldTile = targetTile;
	if (state == GhostState::DEAD) {
		newTile = homeTile;
	}
	else if (state == GhostState::SCATTER) {
		newTile = scatterTile;
	}
	else {
		// Blinkys tactic
		// Target is directly atop of pacman
		newTile = pacman.getCurrentTile();	
	}
	// Apply changes only if needed
	if (oldTile != newTile) {
		oldTile->getRectangle().setFillColor(sf::Color::Transparent);
		this->targetTile = newTile;
		targetTile->getRectangle().setFillColor(sf::Color(208, 62, 25));
	}



	
}




