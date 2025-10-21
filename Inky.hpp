#pragma once
#include "Ghost.hpp"
class Inky : public Ghost
{
public:
	Inky(Grid* grid);

	void updateTarget(Pacman& pacman, std::vector<Ghost*> ghosts) override;

private:


};

