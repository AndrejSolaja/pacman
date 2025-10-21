#pragma once
#include "Tile.hpp"
#include "Enums.hpp"
#include "Consts.hpp"

class Grid
{
public:
	Grid() : gridBackground(ResourceManager::instance().getTexture("resources/sprites.png")) {};
	Grid(std::vector<std::string> gridLayout);


	std::vector<std::vector<Tile>>& getGrid() { return grid; }
	bool isShapeInTile(const sf::Shape& shape, const Tile& tile);
	bool isShapeInTile(const sf::Sprite& shape, const Tile& tile);
	void render(sf::RenderWindow& window, bool showGrid);
	int getColCnt() const { return colCnt; }
	int getRowCnt() const { return rowCnt; }
	Tile* nextTile(Tile* srcTile, DirectionEnum direction);
	float tileDistance(Tile* tile1, Tile* tile2, Tile* currentTile);

	
private:
	int rowCnt, colCnt;
	std::vector<std::vector<Tile>> grid;
	sf::Sprite gridBackground;

};

