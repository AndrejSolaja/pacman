#include "Tile.hpp"
#include "Consts.hpp"

Tile::Tile(int row, int col, sf::Vector2f position, sf::Vector2f tileSize, TileType tileType, FoodType foodType)
	: col(col), row(row), tileType(tileType), foodType(foodType), foodSprite(ResourceManager::instance().getTexture("resources/sprites.png"))
{

	if (foodType != FoodType::NONE) {
		foodActive = true;
		if (foodType == FoodType::BASIC) {
			foodSprite.setTexture(ResourceManager::instance().getTexture("resources/sprites.png"));
			foodSprite.setTextureRect(sf::IntRect({ 8, 8 }, { 8, 8 }));
		}
		else if (foodType == FoodType::BIG) {
			foodSprite.setTexture(ResourceManager::instance().getTexture("resources/sprites.png"));
			foodSprite.setTextureRect(sf::IntRect({ 8, 24 }, { 8, 8 }));
		}
		foodSprite.setScale({ SCALE * 1.f, SCALE * 1.f });
		foodSprite.setPosition(position);
	}
		
	rectangle.setSize(tileSize);
	rectangle.setPosition(position);
	rectangle.setFillColor(sf::Color::Transparent);
	rectangle.setOutlineThickness(1);
}

sf::Vector2f Tile::getCenterPosition() const
{
	sf::FloatRect bounds = this->rectangle.getGlobalBounds();
	sf::Vector2f shapeCenter = sf::Vector2f(bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f);
	return shapeCenter;
}

int Tile::eatFood()
{
	foodActive = false;
	if (foodType == FoodType::BASIC)
		return 100;
	if (foodType == FoodType::BIG)
		return 500;
}
