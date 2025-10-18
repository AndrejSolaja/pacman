#pragma once
#include "SFML/Graphics.hpp"


class ResourceManager
{
public:
	static ResourceManager& instance() {
		static ResourceManager instance;
		return instance;
	}

	sf::Texture& getTexture(const std::string& filename);
	sf::Font& getFont(const std::string& filename);

private:
	std::unordered_map<std::string, std::unique_ptr<sf::Texture>> textures;
	std::unordered_map<std::string, std::unique_ptr<sf::Font>> fonts;
	ResourceManager() = default;

};

