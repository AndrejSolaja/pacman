#include "Blinky.hpp"

Blinky::Blinky(Grid* grid) 
	: Ghost(sf::IntRect({ 457, 65 }, { 14, 14 }), { 13.5 * 24, 14.5 * 24 }, GHOST_START_SPEED, DirectionEnum::NONE, grid, &grid->getGrid()[0][0])
{
	//NONE ( Wont be used, but needs all directions defined )
	Animation noneAnimation = Animation(&getSprite());
	noneAnimation.addFrame({ sf::IntRect({457, 65}, {14, 14}), 0.1 });
	animationController.addStateAnimation(DirectionEnum::NONE, noneAnimation);

	//RIGHT
	Animation rightAnimation = Animation(&getSprite());
	rightAnimation.addFrame({ sf::IntRect({457, 65}, {14, 14}), 0.1 });
	rightAnimation.addFrame({ sf::IntRect({473, 65}, {14, 14}), 0.1 });
	animationController.addStateAnimation(DirectionEnum::RIGHT, rightAnimation);

	//LEFT
	Animation leftAnimation = Animation(&getSprite());
	leftAnimation.addFrame({ sf::IntRect({489, 65}, {14, 14}), 0.1 });
	leftAnimation.addFrame({ sf::IntRect({505, 65}, {14, 14}), 0.1 });
	animationController.addStateAnimation(DirectionEnum::LEFT, leftAnimation);

	//UP
	Animation upAnimation = Animation(&getSprite());
	upAnimation.addFrame({ sf::IntRect({521, 65}, {14, 14}), 0.1 });
	upAnimation.addFrame({ sf::IntRect({537, 65}, {14, 14}), 0.1 });
	animationController.addStateAnimation(DirectionEnum::UP, upAnimation);

	//DOWN
	Animation downAnimation = Animation(&getSprite());
	downAnimation.addFrame({ sf::IntRect({553, 65}, {14, 14}), 0.1 });
	downAnimation.addFrame({ sf::IntRect({569, 65}, {14, 14}), 0.1 });
	animationController.addStateAnimation(DirectionEnum::DOWN, downAnimation);
}

void Blinky::updateTarget(Actor& pacman)
{
	targetTile = pacman.getCurrentTile();
}




