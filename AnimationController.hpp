#pragma once
#include "Animation.hpp"
#include "Enums.hpp"
#include <unordered_map>
class AnimationController
{
public:

	void addStateAnimation(DirectionEnum direction, Animation animation) {
		animations[direction] = animation;
	}
	void update(float delta, DirectionEnum direction) {
		// Change state if needed
		if (direction != currentDirection) {
			if (direction == DirectionEnum::NONE) {
				animations[currentDirection].stop();
				return;
			}
			animations[currentDirection].stop();
			animations[currentDirection].reset();

			currentDirection = direction;
			animations[currentDirection].play();

		}
		animations[currentDirection].updateAnimation(delta);

	}

private:

	std::unordered_map<DirectionEnum, Animation> animations;
	DirectionEnum currentDirection = DirectionEnum::NONE;

};

