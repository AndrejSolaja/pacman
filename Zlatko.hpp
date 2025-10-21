#pragma once
#include "Ghost.hpp"
class Zlatko : public Ghost
{
public:
	Zlatko(Grid* grid);

	void updateTarget(Pacman& pacman, std::vector<Ghost*> ghosts) override;

private:


};

