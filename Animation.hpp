#pragma once
#include "SFML/Graphics.hpp"

struct Frame {
	sf::IntRect rect;
	float duration;
};

class Animation
{
public:
	Animation() {}
	Animation(sf::Sprite* sprite) : sprite(sprite) {}

	Frame& getFrame(int index) { return frames[index]; }

	void addFrame(Frame&& frame);
	void updateAnimation(float elapsed);

	void reset();
	void play() { playing = true; }
	void stop() { playing = false; }

private:
	sf::Sprite* sprite;
	std::vector<Frame> frames;
	int currentFrame = 0;
	float animationLength = 0.0;
	float animationProgress = 0.0;
	float animationCheckpoint = 0.0;
	bool playing;
};

