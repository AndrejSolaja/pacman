#include "ResourceManager.hpp"

sf::Texture& ResourceManager::getTexture(const std::string& filename)
{
    // Check if already defined 
    auto it = textures.find(filename);
    if (it != textures.end()) {
        return *(it->second);
    }

    // load new texture
    std::unique_ptr<sf::Texture> texture = std::make_unique<sf::Texture>();
    if (!texture->loadFromFile(filename)) {
        throw std::runtime_error("Failed to load texture: " + filename);
    }

    sf::Texture& texRef = *texture;
    textures[filename] = std::move(texture);
    return texRef;

}

sf::Font& ResourceManager::getFont(const std::string& filename)
{
    // Check if already defined 
    auto it = fonts.find(filename);
    if (it != fonts.end()) {
        return *(it->second);
    }

    // load new font
    std::unique_ptr<sf::Font> font = std::make_unique<sf::Font>();
    if (!font->openFromFile(filename)) {
        throw std::runtime_error("Failed to load font: " + filename);
    }

    sf::Font& fontRef = *font;
    fonts[filename] = std::move(font);
    return fontRef;
}
