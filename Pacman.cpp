#include "Pacman.hpp"

Pacman::Pacman(Grid* grid)
    : Actor(sf::IntRect({ 473, 1 }, { 13, 13 }), { 13.5 * 24, 26.5 * 24 }, PACMAN_START_SPEED, DirectionEnum::RIGHT, grid)
{
	//NONE ( Wont be used, but needs all directions defined )
	Animation noneAnimation = Animation(&getSprite());
	noneAnimation.addFrame({ sf::IntRect({473, 1}, {13, 13}), 0.1 });
	animationController.addStateAnimation(DirectionEnum::NONE, noneAnimation);

	//RIGHT
	Animation rightAnimation = Animation(&getSprite());
	rightAnimation.addFrame({ sf::IntRect({473, 1}, {13, 13}), 0.1 });
	rightAnimation.addFrame({ sf::IntRect({457, 1}, {13, 13}), 0.1 });
	animationController.addStateAnimation(DirectionEnum::RIGHT, rightAnimation);

	//LEFT
	Animation leftAnimation = Animation(&getSprite());
	leftAnimation.addFrame({ sf::IntRect({473, 17}, {13, 13}), 0.1 });
	leftAnimation.addFrame({ sf::IntRect({457, 17}, {13, 13}), 0.1 });
	animationController.addStateAnimation(DirectionEnum::LEFT, leftAnimation);

	//UP
	Animation upAnimation = Animation(&getSprite());
	upAnimation.addFrame({ sf::IntRect({473, 33}, {13, 13}), 0.1 });
	upAnimation.addFrame({ sf::IntRect({457, 33}, {13, 13}), 0.1 });
	animationController.addStateAnimation(DirectionEnum::UP, upAnimation);

	//DOWN
	Animation downAnimation = Animation(&getSprite());
	downAnimation.addFrame({ sf::IntRect({473, 49}, {13, 13}), 0.1 });
	downAnimation.addFrame({ sf::IntRect({457, 49}, {13, 13}), 0.1 });
	animationController.addStateAnimation(DirectionEnum::DOWN, downAnimation);
}

void Pacman::updateMovement()
{
	Actor::updateMovement();
    //Collision with wall
    Tile* nextTile = grid->nextTile(currentTile, direction);
    if (!nextTile->isLegal() && isNearCenter()) {
        sprite.setPosition(currentTile->getCenterPosition());
        direction = DirectionEnum::NONE;
    }

    // Check if eating food
    if (currentTile->hasFood() && isNearCenter()) {
        score += currentTile->eatFood();
    }

}
