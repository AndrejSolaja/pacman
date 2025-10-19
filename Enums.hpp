#pragma once
#include <ostream>

enum class DirectionEnum {
	NONE,
	LEFT,
	RIGHT,
	UP,
	DOWN
};

enum class GhostState {
	BASE,
	CHASE,
	SCATTER,
	FRIGHTENED,
	DEAD
};

inline std::ostream& operator<<(std::ostream& os, DirectionEnum dir) {
	switch (dir) {
	case DirectionEnum::NONE:  return os << "NONE";
	case DirectionEnum::LEFT:  return os << "LEFT";
	case DirectionEnum::RIGHT: return os << "RIGHT";
	case DirectionEnum::UP:    return os << "UP";
	case DirectionEnum::DOWN:  return os << "DOWN";
	default:                   return os << "UNKNOWN";
	}
}

inline bool isReverse(DirectionEnum dir1, DirectionEnum dir2) {
	if (dir1 == DirectionEnum::LEFT && dir2 == DirectionEnum::RIGHT
		|| dir1 == DirectionEnum::RIGHT && dir2 == DirectionEnum::LEFT
		|| dir1 == DirectionEnum::UP && dir2 == DirectionEnum::DOWN
		|| dir1 == DirectionEnum::DOWN && dir2 == DirectionEnum::UP) {
		return true;
	}
	return false;
}