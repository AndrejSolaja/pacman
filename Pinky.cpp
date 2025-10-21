#include "Pinky.hpp"
#include "Pacman.hpp"
#include <iostream>

Pinky::Pinky(Grid* grid)
	: Ghost(sf::IntRect({ 457, 81 }, { 14, 14 }), { 13.5 * 24, 17.5 * 24 }, GHOST_START_SPEED, DirectionEnum::NONE, grid, & grid->getGrid()[14][14], & grid->getGrid()[1][1])
{
	// BASE ANIMATION
	//NONE ( Wont be used, but needs all directions defined )
	Animation noneAnimation = Animation(&getSprite());
	noneAnimation.addFrame({ sf::IntRect({457, 81}, {14, 14}), 0.1 });
	noneAnimation.addFrame({ sf::IntRect({473, 81}, {14, 14}), 0.1 });
	animationController.addStateAnimation(GhostState::BASE, DirectionEnum::NONE, noneAnimation);
	animationController.addStateAnimation(GhostState::CHASE, DirectionEnum::NONE, noneAnimation);
	animationController.addStateAnimation(GhostState::SCATTER, DirectionEnum::NONE, noneAnimation);

	//RIGHT
	Animation rightAnimation = Animation(&getSprite());
	rightAnimation.addFrame({ sf::IntRect({457, 81}, {14, 14}), 0.1 });
	rightAnimation.addFrame({ sf::IntRect({473, 81}, {14, 14}), 0.1 });
	animationController.addStateAnimation(GhostState::BASE, DirectionEnum::RIGHT, rightAnimation);
	animationController.addStateAnimation(GhostState::CHASE, DirectionEnum::RIGHT, rightAnimation);
	animationController.addStateAnimation(GhostState::SCATTER, DirectionEnum::RIGHT, rightAnimation);

	//LEFT
	Animation leftAnimation = Animation(&getSprite());
	leftAnimation.addFrame({ sf::IntRect({489, 81}, {14, 14}), 0.1 });
	leftAnimation.addFrame({ sf::IntRect({505, 81}, {14, 14}), 0.1 });
	animationController.addStateAnimation(GhostState::BASE, DirectionEnum::LEFT, leftAnimation);
	animationController.addStateAnimation(GhostState::CHASE, DirectionEnum::LEFT, leftAnimation);
	animationController.addStateAnimation(GhostState::SCATTER, DirectionEnum::LEFT, leftAnimation);

	//UP
	Animation upAnimation = Animation(&getSprite());
	upAnimation.addFrame({ sf::IntRect({521, 81}, {14, 14}), 0.1 });
	upAnimation.addFrame({ sf::IntRect({537, 81}, {14, 14}), 0.1 });
	animationController.addStateAnimation(GhostState::BASE, DirectionEnum::UP, upAnimation);
	animationController.addStateAnimation(GhostState::CHASE, DirectionEnum::UP, upAnimation);
	animationController.addStateAnimation(GhostState::SCATTER, DirectionEnum::UP, upAnimation);

	//DOWN
	Animation downAnimation = Animation(&getSprite());
	downAnimation.addFrame({ sf::IntRect({553, 81}, {14, 14}), 0.1 });
	downAnimation.addFrame({ sf::IntRect({569, 81}, {14, 14}), 0.1 });
	animationController.addStateAnimation(GhostState::BASE, DirectionEnum::DOWN, downAnimation);
	animationController.addStateAnimation(GhostState::CHASE, DirectionEnum::DOWN, downAnimation);
	animationController.addStateAnimation(GhostState::SCATTER, DirectionEnum::DOWN, downAnimation);
}


void Pinky::updateTarget(Pacman& pacman, std::vector<Ghost*> ghosts)
{
	Tile* newTile = targetTile, *oldTile = targetTile;
	if (state == GhostState::DEAD) {
		newTile = homeTile;
	}
	else if (state == GhostState::SCATTER) {
		newTile = scatterTile;
	}
	else {
		// Pinky tactic
		// Target is 4 tiles ahead of pacman

		// Don't calculate when stuck in wall
		if (pacman.getDirection() == DirectionEnum::NONE) {
			return;
		}

		int targetRow = pacman.getCurrentTile()->getRow();
		int targetCol = pacman.getCurrentTile()->getCol();
		

		if (pacman.getDirection() == DirectionEnum::LEFT) {
			targetCol -= 4;
		}
		if (pacman.getDirection() == DirectionEnum::RIGHT) {
			targetCol += 4;
		}
		if (pacman.getDirection() == DirectionEnum::DOWN) {
			targetRow += 4;
		}
		if (pacman.getDirection() == DirectionEnum::UP) {
			targetRow -= 4;
		}

		targetRow = std::clamp(targetRow, 0, grid->getRowCnt() - 1);
		targetCol = std::clamp(targetCol, 0, grid->getColCnt() - 1);
		
		newTile = &grid->getGrid()[targetRow][targetCol];

		//Tile* tile = grid->nextTile(pacman.getCurrentTile(), pacman.getDirection());	// first
		//tile = grid->nextTile(tile, pacman.getDirection());								// second
 	//	tile = grid->nextTile(tile, pacman.getDirection());								// third

		//newTile = grid->nextTile(tile, pacman.getDirection());							// fourth
	}

	// Apply changes only if needed
	if (oldTile != newTile) {
		oldTile->getRectangle().setFillColor(sf::Color::Transparent);
		this->targetTile = newTile;
		targetTile->getRectangle().setFillColor(sf::Color(234, 130, 229));
	}

}




