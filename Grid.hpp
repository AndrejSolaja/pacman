#pragma once
#include "Tile.hpp"
#include "Enums.hpp"

#define GRID_TOP_OFFSET 3
#define GRID_BOTTOM_OFFSET 2
#define TILE_SIZE 24
#define GRID_COL_COUNT 28
#define GRID_ROW_COUNT 31

class Grid
{
public:
	Grid() {};
	Grid(std::vector<std::string> gridLayout);


	std::vector<std::vector<Tile>>& getGrid() { return grid; }
	bool isShapeInTile(const sf::Shape& shape, const Tile& tile);
	void render(sf::RenderWindow& window);
	int getColCnt() const { return colCnt; }
	int getRowCnt() const { return rowCnt; }
	Tile* nextTile(Tile* srcTile, DirectionEnum direction);

	
private:
	int rowCnt, colCnt;
	std::vector<std::vector<Tile>> grid;

};

