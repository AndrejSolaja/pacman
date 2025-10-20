#pragma once
#include "Ghost.hpp"
class Blinky : public Ghost
{
public:
	Blinky(Grid* grid);

	void updateTarget(Actor& pacman) override;

private:


};

