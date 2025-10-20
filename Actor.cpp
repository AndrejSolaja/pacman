#include "Actor.hpp"
#include "Consts.hpp"

Actor::Actor(sf::IntRect intRect, sf::Vector2f position, float speed, DirectionEnum direction, Grid* grid)
	: sprite(ResourceManager::instance().getTexture("resources/sprites.png")), speed(speed), direction(direction), grid(grid)
{
	sprite.setTextureRect(intRect);
	sprite.setScale({ SCALE * 1.f, SCALE * 1.f });
	// Set origin to center of sprite
	sprite.setPosition(position);
	sprite.setOrigin({ sprite.getLocalBounds().size.x / 2.f, sprite.getLocalBounds().size.y / 2.f });

}

void Actor::updateActorTile(Grid& grid)
{
	 for (int i = 0; i < grid.getRowCnt(); i++) {
        for (int j = 0; j < grid.getColCnt(); j++) {
            if (grid.isShapeInTile(sprite, grid.getGrid()[i][j])) {
                if (currentTile != nullptr) {
                    Tile* previousTile = currentTile;
                    previousTile->getRectangle().setFillColor(sf::Color::Transparent);
                }
                currentTile = &grid.getGrid()[i][j];
                currentTile->getRectangle().setFillColor(sf::Color::Red);
            }
            
        }
    }
}

void Actor::render(sf::RenderWindow& window) {
    window.draw(sprite);
}

void Actor::takeTurn(DirectionEnum newDirection) {
    // allign player to center
    sf::Vector2f center = currentTile->getCenterPosition();

    if (!isReverse(direction, newDirection))
        sprite.setPosition(center);

    direction = newDirection;
}

bool Actor::isNearCenter()
{
    // Check if player center is near playerTile center
    sf::Vector2f pacmanPosition = sprite.getPosition();

    //sf::Vector2f playerPosition = player.getPosition();
    sf::Vector2f tileCenterPosition = currentTile->getCenterPosition();

    float diff = std::max(std::abs(pacmanPosition.x - tileCenterPosition.x),
        std::abs(pacmanPosition.y - tileCenterPosition.y));

    return diff < PACMAN_START_SPEED;

}

void Actor::updateMovement()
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
        sprite.move({ -speed, 0 });
    }
    if (direction == DirectionEnum::RIGHT) {
        sprite.move({ speed, 0 });
    }
    if (direction == DirectionEnum::DOWN) {
        sprite.move({ 0, speed });
    }
    if (direction == DirectionEnum::UP) {
        sprite.move({ 0, -speed });
    }

    // Check if outside of map for teleport
    Tile* nextTile = grid->nextTile(currentTile, direction);
    if (sprite.getPosition().x < -sprite.getLocalBounds().size.x) {
        sprite.setPosition(nextTile->getCenterPosition() + sf::Vector2f{ nextTile->getRectangle().getSize().x * 1.f, 0.f });
    }
    if (sprite.getPosition().x > RESOLUTION_X + sprite.getLocalBounds().size.x) {
        sprite.setPosition(nextTile->getCenterPosition() - sf::Vector2f{ nextTile->getRectangle().getSize().x * 1.f, 0.f });
    }

}

