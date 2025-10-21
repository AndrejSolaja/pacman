#include "Pacman.hpp"
#include "Game.hpp"

Pacman::Pacman(Grid* grid)
    : Actor(sf::IntRect({ 473, 1 }, { 13, 13 }), { 13.5 * 24, 26.5 * 24 }, PACMAN_START_SPEED, DirectionEnum::RIGHT, grid)
{
	// BASIC
		//NONE ( Wont be used, but needs all directions defined )
		Animation noneAnimation = Animation(&getSprite());
		noneAnimation.addFrame({ sf::IntRect({473, 1}, {13, 13}), 0.1 });
		animationController.addStateAnimation(PacmanState::ALIVE, DirectionEnum::NONE, noneAnimation);
		animationController.addStateAnimation(PacmanState::FRIGHTENED, DirectionEnum::NONE, noneAnimation);

		//RIGHT
		Animation rightAnimation = Animation(&getSprite());
		rightAnimation.addFrame({ sf::IntRect({473, 1}, {13, 13}), 0.1 });
		rightAnimation.addFrame({ sf::IntRect({457, 1}, {13, 13}), 0.1 });
		animationController.addStateAnimation(PacmanState::ALIVE, DirectionEnum::RIGHT, rightAnimation);
		animationController.addStateAnimation(PacmanState::FRIGHTENED, DirectionEnum::RIGHT, rightAnimation);

		//LEFT
		Animation leftAnimation = Animation(&getSprite());
		leftAnimation.addFrame({ sf::IntRect({473, 17}, {13, 13}), 0.1 });
		leftAnimation.addFrame({ sf::IntRect({457, 17}, {13, 13}), 0.1 });
		animationController.addStateAnimation(PacmanState::ALIVE, DirectionEnum::LEFT, leftAnimation);
		animationController.addStateAnimation(PacmanState::FRIGHTENED, DirectionEnum::LEFT, leftAnimation);

		//UP
		Animation upAnimation = Animation(&getSprite());
		upAnimation.addFrame({ sf::IntRect({473, 33}, {13, 13}), 0.1 });
		upAnimation.addFrame({ sf::IntRect({457, 33}, {13, 13}), 0.1 });
		animationController.addStateAnimation(PacmanState::ALIVE, DirectionEnum::UP, upAnimation);
		animationController.addStateAnimation(PacmanState::FRIGHTENED, DirectionEnum::UP, upAnimation);

		//DOWN
		Animation downAnimation = Animation(&getSprite());
		downAnimation.addFrame({ sf::IntRect({473, 49}, {13, 13}), 0.1 });
		downAnimation.addFrame({ sf::IntRect({457, 49}, {13, 13}), 0.1 });
		animationController.addStateAnimation(PacmanState::ALIVE, DirectionEnum::DOWN, downAnimation);
		animationController.addStateAnimation(PacmanState::FRIGHTENED, DirectionEnum::DOWN, downAnimation);
	//DEAD
		Animation deathAnimation = Animation(&getSprite());
		deathAnimation.addFrame({ sf::IntRect({488, 1}, {15, 14}), 0.4 });
		deathAnimation.addFrame({ sf::IntRect({504, 1}, {15, 14}), 0.2 });
		deathAnimation.addFrame({ sf::IntRect({520, 1}, {15, 14}), 0.2 });
		deathAnimation.addFrame({ sf::IntRect({536, 1}, {15, 14}), 0.2 });
		deathAnimation.addFrame({ sf::IntRect({552, 1}, {15, 14}), 0.2 });
		deathAnimation.addFrame({ sf::IntRect({552, 1}, {15, 14}), 0.2 });
		deathAnimation.addFrame({ sf::IntRect({568, 1}, {15, 14}), 0.1 });
		deathAnimation.addFrame({ sf::IntRect({584, 1}, {15, 14}), 0.1 });
		deathAnimation.addFrame({ sf::IntRect({600, 1}, {15, 14}), 0.1 });
		deathAnimation.addFrame({ sf::IntRect({616, 1}, {15, 14}), 0.1 });
		deathAnimation.addFrame({ sf::IntRect({632, 1}, {15, 14}), 0.1 });
		deathAnimation.addFrame({ sf::IntRect({648, 1}, {15, 14}), 0.1 });
		deathAnimation.addFrame({ sf::IntRect({664, 4}, {15, 14}), 0.4 });
		animationController.addStateAnimation(PacmanState::DEAD, DirectionEnum::NONE, deathAnimation);
		animationController.addStateAnimation(PacmanState::DEAD, DirectionEnum::UP, deathAnimation);
		animationController.addStateAnimation(PacmanState::DEAD, DirectionEnum::DOWN, deathAnimation);
		animationController.addStateAnimation(PacmanState::DEAD, DirectionEnum::LEFT, deathAnimation);
		animationController.addStateAnimation(PacmanState::DEAD, DirectionEnum::RIGHT, deathAnimation);


}

float Pacman::getSpeed() const
{
	switch (state) {
	case PacmanState::DEAD:
		return 0;
	case PacmanState::FRIGHTENED:
		return PACMAN_FRIGHT_SPEED;
	default:
		return PACMAN_START_SPEED;
	}
}

void Pacman::updateMovement(Game* game)
{
	Actor::updateMovement(game);

    //Collision with wall
    Tile* nextTile = grid->nextTile(currentTile, direction);
    if (!nextTile->isLegal() && isNearCenter()) {
        sprite.setPosition(currentTile->getCenterPosition());
        direction = DirectionEnum::NONE;
    }

    // Check if eating food
    if (currentTile->hasFood() && isNearCenter()) {
        score += currentTile->eatFood();
		game->foodLeft--;
		if (currentTile->getFoodType() == FoodType::BIG) {
			game->triggerFright();
		}
		if (game->foodLeft == 0) {
			game->triggerEnd();
		}
    }

	// Check collision with ghost
	for (auto& ghost : game->ghosts) {
		GhostState ghostState = ghost->getState();
		if (currentTile == ghost->getCurrentTile()) {
			if (ghostState == GhostState::FRIGHTENED) {
				// Pacman eats ghost
				ghost->setState(GhostState::DEAD);
				score += 200;
			}
			else if (ghostState == GhostState::CHASE || ghostState == GhostState::SCATTER) {
				// Pacman dies
				// IGNORE DEATH WHILE TESTING
				//game->triggerEnd();

			}

		}
	}
	

}
