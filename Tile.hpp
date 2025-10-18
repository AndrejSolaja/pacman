#pragma once
#include <SFML/Graphics.hpp>

class Tile
{
public:
	enum TileType {
		WALL,
		LEGAL,
		GHOST_START
	};

	Tile() {}
	Tile(int row, int col, sf::Vector2f position, sf::Vector2f tileSize, TileType type);

	int getCol() const { return col; }
	int getRow() const  { return row; }
	sf::RectangleShape& getRectangle() { return rectangle; }
	const sf::RectangleShape& getRectangle() const { return rectangle; }
	TileType getType() const { return type; }
	bool isLegal() const { return type == LEGAL; }
	
	sf::Vector2f getCenterPosition() const;
	bool hasFood() const { return food; }

private:
	int row, col;
	sf::RectangleShape rectangle;
	TileType type;

	bool food;


};

