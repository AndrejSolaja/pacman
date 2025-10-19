#include "Ghost.hpp"

Ghost::Ghost(sf::IntRect intRect, sf::Vector2f position, float speed, DirectionEnum direction)
	: Actor(intRect, position, speed, direction)
{
}
