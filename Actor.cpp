#include "Actor.hpp"
#include "Consts.hpp"

Actor::Actor(sf::IntRect intRect, sf::Vector2f position, float speed, DirectionEnum direction)
	: sprite(ResourceManager::instance().getTexture("resources/sprites.png")), speed(speed), direction(direction)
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


