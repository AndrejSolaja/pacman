#pragma once
#include "Ghost.hpp"
class Blinky : public Ghost
{
public:
	Blinky(Grid* grid);

	void updateTarget(Pacman& pacman, std::vector<Ghost*> ghosts) override;

private:


};

