#include "Tile.hpp"

Tile::Tile(int row, int col, sf::Vector2f position, sf::Vector2f tileSize, TileType type) : col(col), row(row), type(type)
{
	rectangle.setSize(tileSize);
	rectangle.setPosition(position);
	rectangle.setOutlineThickness(1);
	rectangle.setFillColor(sf::Color::Transparent);
	if (type == LEGAL) rectangle.setOutlineColor(sf::Color::White);
	else if (type == WALL) {
		rectangle.setOutlineColor(sf::Color::Blue);
		rectangle.setFillColor(sf::Color::Blue);
	}
}

sf::Vector2f Tile::getCenterPosition() const
{
	sf::FloatRect bounds = this->rectangle.getGlobalBounds();
	sf::Vector2f shapeCenter = sf::Vector2f(bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f);
	return shapeCenter;
}
