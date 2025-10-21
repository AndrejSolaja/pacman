#pragma once
#include "Ghost.hpp"
class Clyde : public Ghost
{
public:
	Clyde(Grid* grid);

	void updateTarget(Pacman& pacman, std::vector<Ghost*> ghosts) override;

private:


};

