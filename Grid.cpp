#include "Grid.hpp"
#include <iostream>


Grid::Grid(std::vector<std::string> gridLayout)
{
	rowCnt = gridLayout.size();
	colCnt = gridLayout[0].size();

	if (rowCnt != GRID_ROW_COUNT || colCnt != GRID_COL_COUNT) {
		std::cout << "ERROR: Wrong grid dimensions" << std::endl;
		std::exit(1);
	}

	grid = std::vector<std::vector<Tile>>(31, std::vector<Tile>(28, Tile()));

	for (int i = 0; i < rowCnt; i++) {
		for (int j = 0; j < colCnt; j++) {
			Tile tile = Tile(
				i,
				j,
				sf::Vector2f(
					static_cast<float>(j * TILE_SIZE),
					static_cast<float>(GRID_TOP_OFFSET * TILE_SIZE + i * TILE_SIZE)
				),
				sf::Vector2f(
					static_cast<float>(TILE_SIZE),
					static_cast<float>(TILE_SIZE)
				),
				gridLayout[i][j] == 'X' ? Tile::WALL : Tile::LEGAL
			);
			grid[i][j] = tile;
		}
	}

}

bool Grid::isShapeInTile(const sf::Shape& shape, const Tile& tile)
{
	sf::FloatRect bounds = shape.getGlobalBounds();
	sf::Vector2f shapeCenter = sf::Vector2f(bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f);
	return tile.getRectangle().getGlobalBounds().contains(shapeCenter);
}

void Grid::render(sf::RenderWindow& window) {
	for (int i = 0; i < rowCnt; i++) {
		for (int j = 0; j < colCnt; j++) {
			window.draw(grid[i][j].getRectangle());
		}
	}

}

Tile* Grid::nextTile(Tile* srcTile, DirectionEnum direction)
{
	int currentCol = srcTile->getCol();
	int currentRow = srcTile->getRow();
	int newCol = 0, newRow = 0;
	switch (direction) {
	case DirectionEnum::NONE:
		return srcTile;
		break;
	case DirectionEnum::UP:
		newCol = currentCol;
		newRow = currentRow - 1;
		break;
	case DirectionEnum::DOWN:
		newCol = currentCol;
		newRow = currentRow + 1;
		break;
	case DirectionEnum::LEFT:
		newCol = currentCol - 1;
		newRow = currentRow;
		break;
	case DirectionEnum::RIGHT:
		newCol = currentCol + 1;
		newRow = currentRow;
		break;
	}
	if (newCol == -1) {
		int a = 3;
		a++;
	}

	newCol = ((newCol % getColCnt()) + getColCnt()) % getColCnt();
	newRow = ((newRow % getRowCnt()) + getRowCnt()) % getRowCnt();

	if (newCol == 0) {
		int a = 3;
		a++;
	}
	return &grid[newRow][newCol];

}
