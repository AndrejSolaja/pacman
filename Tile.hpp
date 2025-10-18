#pragma once
#include <SFML/Graphics.hpp>
#include "ResourceManager.hpp"

class Tile
{
public:
	enum TileType {
		WALL,
		LEGAL,
		GHOST_START
	};

	enum FoodType {
		NONE,
		BASIC,
		BIG
	};

	Tile() : foodSprite(ResourceManager::instance().getTexture("resources/sprites.png")) {}
	Tile(int row, int col, sf::Vector2f position, sf::Vector2f tileSize, TileType tileType, FoodType foodType);

	int getCol() const { return col; }
	int getRow() const  { return row; }
	sf::RectangleShape& getRectangle() { return rectangle; }
	const sf::RectangleShape& getRectangle() const { return rectangle; }
	TileType getTileType() const { return tileType; }
	bool isLegal() const { return tileType == LEGAL; }
	
	sf::Vector2f getCenterPosition() const;
	bool hasFood() const { return foodActive; }
	int eatFood();
	FoodType getFoodType() const { return foodType; }
	sf::Sprite& getFoodSprite()  { return foodSprite; }
	const sf::Sprite& getFoodSprite() const { return foodSprite; }

private:
	int row, col;
	sf::RectangleShape rectangle;
	TileType tileType;

	bool foodActive = false;
	FoodType foodType = NONE;

	sf::Sprite foodSprite;
};

