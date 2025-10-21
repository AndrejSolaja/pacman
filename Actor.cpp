#include "Actor.hpp"
#include "Consts.hpp"
#include "Enums.hpp"
#include "Game.hpp"

template<typename StateEnum>
Actor<StateEnum>::Actor(sf::IntRect intRect, sf::Vector2f position, float speed, DirectionEnum direction, Grid* grid)
	: sprite(ResourceManager::instance().getTexture("resources/sprites.png")), speed(speed), direction(direction), grid(grid)
{
	sprite.setTextureRect(intRect);
	sprite.setScale({ SCALE * 1.f, SCALE * 1.f });
	// Set origin to center of sprite
	sprite.setPosition(position);
	sprite.setOrigin({ sprite.getLocalBounds().size.x / 2.f, sprite.getLocalBounds().size.y / 2.f });

}

template<typename StateEnum>
void Actor<StateEnum>::updateActorTile(Grid& grid)
{
	for (int i = 0; i < grid.getRowCnt(); i++) {
		for (int j = 0; j < grid.getColCnt(); j++) {
			if (grid.isShapeInTile(sprite, grid.getGrid()[i][j])) {
				currentTile = &grid.getGrid()[i][j];
				return;
			}
		}
	}
}

template<typename StateEnum>
void Actor<StateEnum>::render(sf::RenderWindow& window) {
	window.draw(sprite);
}

template<typename StateEnum>
void Actor<StateEnum>::takeTurn(DirectionEnum newDirection) {
	// allign player to center
	sf::Vector2f center = currentTile->getCenterPosition();

	if (!isReverse(direction, newDirection))
		sprite.setPosition(center);

	direction = newDirection;
}

template<typename StateEnum>
bool Actor<StateEnum>::isNearCenter()
{
	// Check if player center is near playerTile center
	sf::Vector2f pacmanPosition = sprite.getPosition();

	//sf::Vector2f playerPosition = player.getPosition();
	sf::Vector2f tileCenterPosition = currentTile->getCenterPosition();

	float diff = std::max(std::abs(pacmanPosition.x - tileCenterPosition.x),
		std::abs(pacmanPosition.y - tileCenterPosition.y));

	return diff < getSpeed();
}

template<typename StateEnum>
void Actor<StateEnum>::updateMovement(Game* game)
{
	//Turns
	if (queuedDirection != DirectionEnum::NONE) {
		Tile* nextTile = grid->nextTile(currentTile, queuedDirection);
		if (nextTile->isLegal() && (isNearCenter() || isReverse(direction, queuedDirection))) {
			this->takeTurn(queuedDirection);
			queuedDirection = DirectionEnum::NONE;
		}
	}

	// Real Movement 
	if (direction == DirectionEnum::LEFT) {
		sprite.move({ -getSpeed(), 0});
	}
	if (direction == DirectionEnum::RIGHT) {
		sprite.move({ getSpeed(), 0 });
	}
	if (direction == DirectionEnum::DOWN) {
		sprite.move({ 0, getSpeed() });
	}
	if (direction == DirectionEnum::UP) {
		sprite.move({ 0, -getSpeed() });
	}

	// Check if outside of map for teleport
	Tile* nextTile = grid->nextTile(currentTile, direction);
	if (sprite.getPosition().x < -sprite.getLocalBounds().size.x) {
		sprite.setPosition(nextTile->getCenterPosition() + sf::Vector2f{ nextTile->getRectangle().getSize().x * 1.f, 0.f });
	}
	if (sprite.getPosition().x > RESOLUTION_X + sprite.getLocalBounds().size.x) {
		sprite.setPosition(nextTile->getCenterPosition() - sf::Vector2f{ nextTile->getRectangle().getSize().x * 1.f, 0.f });
	}

	// Expand movement logic in derived classes
	// ...

}

template class Actor<PacmanState>;
template class Actor<GhostState>;